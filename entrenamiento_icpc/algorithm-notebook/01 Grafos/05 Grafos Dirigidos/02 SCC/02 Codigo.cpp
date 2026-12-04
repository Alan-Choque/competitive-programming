#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n), rg(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
        rg[v].push_back(u);
    }
    vector<char> vis(n, false);
    vector<int> order;
    order.reserve(n);
    function<void(int)> dfs1 = [&](int u) {
        vis[u] = true;
        for (int v : g[u]) {
            if (!vis[v]) dfs1(v);
        }
        order.push_back(u);
    };
    for (int i = 0; i < n; ++i) {
        if (!vis[i]) dfs1(i);
    }
    vector<int> comp(n, -1);
    function<void(int,int)> dfs2 = [&](int u, int id) {
        comp[u] = id;
        for (int v : rg[u]) {
            if (comp[v] == -1) dfs2(v, id);
        }
    };
    reverse(order.begin(), order.end());
    int cc = 0;
    for (int u : order) {
        if (comp[u] == -1) {
            dfs2(u, cc++);
        }
    }
    cout << cc << '\n';
    return 0;
}