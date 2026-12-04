#include <bits/stdc++.h>
using namespace std;
struct LCA {
    int n, LOG;
    vector<vector<int>> g, up;
    vector<int> depth;
    LCA(int n) : n(n), g(n), depth(n) {
        LOG = 1;
        while ((1 << LOG) <= n) ++LOG;
        up.assign(LOG, vector<int>(n));
    }
    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    void build(int root = 0) {
        vector<int> parent(n, -1), order = {root};
        parent[root] = root;
        for (int i = 0; i < (int)order.size(); ++i) {
            int u = order[i];
            for (int v : g[u]) {
                if (parent[v] != -1) continue;
                parent[v] = u;
                depth[v] = depth[u] + 1;
                order.push_back(v);
            }
        }
        up[0] = parent;
        for (int j = 1; j < LOG; ++j) {
            for (int v = 0; v < n; ++v) {
                up[j][v] = up[j - 1][ up[j - 1][v] ];
            }
        }
    }
    int query(int a, int b) const {
        if (depth[a] < depth[b]) swap(a, b);
        int diff = depth[a] - depth[b];
        for (int j = 0; j < LOG; ++j) {
            if ((diff >> j) & 1) {
                a = up[j][a];
            }
        }
        if (a == b) return a;
        for (int j = LOG - 1; j >= 0; --j) {
            if (up[j][a] != up[j][b]) {
                a = up[j][a];
                b = up[j][b];
            }
        }
        return up[0][a];
    }
    int dist(int a, int b) const {
        int c = query(a, b);
        return depth[a] + depth[b] - 2 * depth[c];
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    LCA lca(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        lca.addEdge(u, v);
    }
    lca.build();
    while (q--) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        cout << lca.query(u, v) + 1 << '\n';
    }
    return 0;
}