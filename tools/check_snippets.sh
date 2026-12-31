#!/bin/bash
# Compile every C++ snippet below the team template, with C++17 and gnu++20.
#
#   tools/check_snippets.sh             check all, fail if one that compiled stops compiling
#   tools/check_snippets.sh FILE...     check only these and show their errors
#   tools/check_snippets.sh --update    check all and save the result as the new baseline
#
# TEMPLATE=path  template to use (default: ~/icpc-notebook/content/00_general/template.cpp)
# JOBS=n         parallel compilations (default: 3)
set -uo pipefail

ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
SRC="$ROOT/algorithms"
DEPS="$ROOT/tools/snippet_deps.txt"
BASELINE="$ROOT/tools/snippet_baseline.tsv"
CACHE="$ROOT/build/check_snippets"
TEMPLATE="$(realpath "${TEMPLATE:-$HOME/icpc-notebook/content/00_general/template.cpp}")"
STANDARDS=(c++17 gnu++20)
export ROOT SRC DEPS CACHE TEMPLATE LC_ALL=C

deps_of() { sed -n "s|^$1: *||p" "$DEPS"; }

check_one() {
    local std=$1 file=$2 deps errors tu
    deps="$(deps_of "$file")"
    if [ "$deps" = fragment ]; then printf '%s\t%s\tSKIP\n' "$file" "$std"; return; fi
    tu="$(for f in "$TEMPLATE" $(printf "$SRC/%s " $deps "$file"); do
        printf '#line 1 "%s"\n' "${f#"$ROOT"/}"; cat "$f"; echo; done)"
    if errors="$(g++ -std="$std" -w -fsyntax-only -include "$CACHE/$std/pch.h" -x c++ - <<<"$tu" 2>&1)"; then
        printf '%s\t%s\tOK\n' "$file" "$std"
    else
        [ -n "${VERBOSE:-}" ] && grep 'error:' <<<"$errors" | head -5 | sed 's/^/    /' >&2
        printf '%s\t%s\t%s\n' "$file" "$std" "$(grep -m1 -oP 'error: \K.*' <<<"$errors")"
    fi
}
export -f deps_of check_one

[ -f "$TEMPLATE" ] || { echo "template not found: $TEMPLATE" >&2; exit 2; }
while read -r f; do
    [ -f "$SRC/$f" ] || { echo "$DEPS: no such snippet: $f" >&2; exit 2; }
done < <(grep -v '^#' "$DEPS" | tr -d ':' | tr ' ' '\n' | grep -vx fragment)

for std in "${STANDARDS[@]}"; do
    pch="$CACHE/$std/pch.h"
    [ "$pch.gch" -nt "$(command -v g++)" ] && continue
    mkdir -p "$CACHE/$std"
    echo '#include <bits/stdc++.h>' > "$pch"
    g++ -std="$std" -w -x c++-header "$pch" -o "$pch.gch" || exit 2
done

update=
if [ "${1:-}" = --update ]; then update=1; shift; fi
if [ $# -gt 0 ]; then
    [ -n "$update" ] && { echo "--update checks every snippet, do not pass files" >&2; exit 2; }
    export VERBOSE=1
    files=()
    for f in "$@"; do
        path="$(realpath -e "$f" 2>/dev/null || realpath -e "$SRC/$f")" || exit 2
        files+=("${path#"$SRC"/}")
    done
else
    mapfile -t files < <(cd "$SRC" && find . -name '*.cpp' -printf '%P\n' | sort)
fi

result="$(for f in "${files[@]}"; do for std in "${STANDARDS[@]}"; do printf '%s\0%s\0' "$std" "$f"; done; done |
    xargs -0 -n2 -P"${JOBS:-3}" bash -c 'check_one "$@"' _ | sort)"

if [ $# -gt 0 ]; then
    echo "$result"
    awk -F'\t' '$3!="OK" && $3!="SKIP"{bad=1} END{exit bad}' <<<"$result"
    exit
fi

awk -F'\t' '{n[$2]++} $3=="OK"{ok[$2]++} $3=="SKIP"{skip[$2]++}
    END{for(s in n) printf "%s: %d of %d compile, %d fragments skipped\n", s, ok[s], n[s], skip[s]}' <<<"$result" | sort
if [ -n "$update" ]; then echo "$result" > "$BASELINE"; echo "baseline saved"; exit; fi

awk -F'\t' '
    NR==FNR {old[$1 FS $2]=$3; next}
    {key=$1 FS $2; good=($3=="OK" || $3=="SKIP"); was=(key in old) ? old[key] : "OK"}
    !good && was=="OK" {print "BROKEN  " $1 " (" $2 "): " $3; bad=1}
    good && was!="OK" && was!="SKIP" {print "FIXED   " $1 " (" $2 ")"; fixed=1}
    END {if(fixed) print "run with --update to save the fixed ones"; exit bad}
' "$BASELINE" <(echo "$result")
