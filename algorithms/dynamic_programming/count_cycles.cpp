/**
 * Nombre: Contar ciclos (DP sobre subconjuntos)
 * Descripcion: Cuenta la cantidad de ciclos simples en un grafo con DP sobre mascaras de
 *   bits (para cada subconjunto, se fija el menor nodo como inicio para no contar repetidos).
 *   El grafo se pasa en la matriz g (n x n). Memoria: n * 2^n long long.
 * Tiempo: O(n^2 * 2^n)
 * Uso: ll c = count_cycles(n, g); // n = cantidad de nodos, g[i][j] = adyacencia
 */
bool bit(int mask, int i) {
    if((mask & 1<<i) != 0) return true;
    return false;
}

int first(int mask, int n) {
    for(int i = 0; i < n; i++) {
        if(bit(mask,i)) {return i;}
    }
    return -1;
}

int count(int mask, int n) {
    int ans = 0;
    for(int i = 0; i < n; i++) {
        if(bit(mask,i)) ans++;
    }
    return ans;
}

ll count_cycles(int n, vector<vector<int>> &g) {
    vector<ll> dp((1<<n)*n, 0); // dp[mask*n + last]
    ll ans = 0;
    for(int mask = 1; mask < (1<<n); mask++) {
        if(count(mask,n) == 1) {
            dp[mask*n + first(mask,n)] = 1;
            continue;
        }
        int f = first(mask,n);
        for(int last = 0; last < n; last++) {
            if(!bit(mask,last) || last == f) continue;
            for(int next = 0; next < n; next++) {
                if(g[last][next]) {
                    dp[mask*n + last] += dp[(mask ^ (1<<last))*n + next];
                }
            }
            if(count(mask,n) >= 3 && g[first(mask,n)][last]) ans += dp[mask*n + last];
        }
    }
    return ans / 2;
}
