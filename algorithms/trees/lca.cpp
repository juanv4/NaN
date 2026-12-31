/**
 * Nombre: LCA (Binary Lifting)
 * Descripcion: Ancestro comun mas bajo con sparse table de ancestros:
 *   jmp[i][j] es el 2^j-esimo ancestro de i. Tambien da la distancia entre
 *   dos nodos. Memoria O(n log n). LOG debe cumplir 2^LOG > n.
 * Tiempo: build O(n log n), query O(log n)
 * Uso: LCA l(n, g, root); l.lca(x,y); l.dist(x,y);
 */
const int LOG = 20;

struct LCA {
    int n, root;  
    vector<vector<int>> g;
    vector<array<int,LOG>> jmp; vector<int> depth; // jmp[i][j] tiene el 2^j-esimo ancestro de i
    void lca_dfs(int x) {
        for(int u : g[x]) {
            if(u == jmp[x][0]) continue;
            jmp[u][0] = x; depth[u] = depth[x]+1;
            lca_dfs(u);
        }
    }

    LCA(int tam, vector<vector<int>> &tree, int r): n(tam),root(r),g(tree) {
        depth.assign(n,0); jmp.resize(n);
        for(auto &j : jmp) j.fill(-1);
        jmp[root][0] = root;
        lca_dfs(root);
        forr(k, 1, LOG){ forn(i, n){
                if(jmp[i][k-1]<0) jmp[i][k] = -1;
                else jmp[i][k] = jmp[jmp[i][k-1]][k-1];
            }
        }
    }

    int lca(int x, int y){
        if(depth[x] < depth[y]) swap(x,y);
        for(int i = LOG-1; i >= 0; i--) {
            if(depth[x]-(1<<i) >= depth[y]) x = jmp[x][i];
        }
        if(x == y) return x;
        for(int i = LOG-1; i >= 0; i--) {
            if(jmp[x][i] != jmp[y][i]) x = jmp[x][i], y = jmp[y][i];
        }
        return jmp[x][0];
    }

    int dist(int x, int y) { 
        return depth[x] + depth[y] - 2 * depth[lca(x,y)];
    }
};
