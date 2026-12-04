#include <bits/stdc++.h>
using namespace std;
struct LowLink {
    int n;
    vector<vector<pair<int,int>>> g;
    vector<int> tin, low;
    vector<bool> articulation;
    vector<pair<int,int>> bridges;
    int timer = 0;
    LowLink(int n)
        : n(n),
          g(n),
          tin(n, -1),
          low(n, -1),
          articulation(n, false) {}
    void addEdge(int u, int v, int id) {
        g[u].push_back({v, id});
        g[v].push_back({u, id});
    }
    void dfs(int u, int parentEdge = -1) {
        tin[u] = low[u] = timer++;
        int children = 0;
        for (auto [v, id] : g[u]) {
            if (id == parentEdge) continue;
            if (tin[v] != -1) {
                low[u] = min(low[u], tin[v]);
            } else {
                dfs(v, id);
                low[u] = min(low[u], low[v]);
                if (low[v] > tin[u]) {
                    bridges.push_back({u, v});
                }
                if (parentEdge != -1 && low[v] >= tin[u]) {
                    articulation[u] = true;
                }
                ++children;
            }
        }
        if (parentEdge == -1 && children >= 2) {
            articulation[u] = true;
        }
    }
    void run() {
        for (int i = 0; i < n; ++i) {
            if (tin[i] == -1) {
                dfs(i);
            }
        }
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    LowLink lowlink(n);
    for (int id = 0; id < m; ++id) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        lowlink.addEdge(u, v, id);
    }
    lowlink.run();
    cout << "BRIDGES " << lowlink.bridges.size() << '\n';
    for (auto [u, v] : lowlink.bridges) {
        cout << u + 1 << ' ' << v + 1 << '\n';
    }
    cout << "ARTICULATION\n";
    for (int i = 0; i < n; ++i) {
        if (lowlink.articulation[i]) {
            cout << i + 1 << ' ';
        }
    }
    cout << '\n';
    return 0;
}