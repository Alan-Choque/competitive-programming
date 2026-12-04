#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<vector<int>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int LOG = 1;
    while ((1 << LOG) <= n) ++LOG;
    vector<vector<int>> up(LOG, vector<int>(n));
    vector<int> depth(n), parent(n, -1);
    parent[0] = 0;
    vector<int> order = {0};
    for (int i = 0; i < (int)order.size(); ++i) {
        int u = order[i];
        for (int v : g[u]) {
            if (v == parent[u]) continue;
            parent[v] = u;
            depth[v] = depth[u] + 1;
            order.push_back(v);
        }
    }
    up[0] = parent;
    for (int j = 1; j < LOG; ++j)
        for (int i = 0; i < n; ++i)
            up[j][i] = up[j - 1][up[j - 1][i]];
    auto lca = [&](int a, int b) {
        if (depth[a] < depth[b]) swap(a, b);
        int d = depth[a] - depth[b];
        for (int j = 0; j < LOG; ++j)
            if (d >> j & 1) a = up[j][a];
        if (a == b) return a;
        for (int j = LOG - 1; j >= 0; --j) {
            if (up[j][a] != up[j][b]) {
                a = up[j][a];
                b = up[j][b];
            }
        }
        return up[0][a];
    };
    auto dist = [&](int a, int b) {
        int z = lca(a, b);
        return depth[a] + depth[b] - 2 * depth[z];
    };
    auto onPath = [&](int a, int b, int x) {
        return dist(a, x) + dist(x, b) == dist(a, b);
    };
    while (q--) {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        --a; --b; --c; --d;
        vector<int> cand = {
            a, b, c, d,
            lca(a, b), lca(c, d),
            lca(a, c), lca(a, d),
            lca(b, c), lca(b, d)
        };
        sort(cand.begin(), cand.end());
        cand.erase(unique(cand.begin(), cand.end()), cand.end());
        vector<int> good;
        for (int x : cand) {
            if (onPath(a, b, x) && onPath(c, d, x))
                good.push_back(x);
        }
        if (good.empty()) {
            cout << 0 << '\n';
            continue;
        }
        int best = 0;
        for (int x : good)
            for (int y : good)
                best = max(best, dist(x, y));
        cout << best + 1 << '\n';
    }
}