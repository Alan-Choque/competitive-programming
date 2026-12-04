#include <bits/stdc++.h>
using namespace std;
const int INF = 1e9;
struct CentroidDecomposition {
    int n;
    vector<vector<int>> g;
    vector<int> sub;
    vector<bool> removed;
    // path[u] = {(centroid, dist(u, centroid)), ...}
    vector<vector<pair<int,int>>> path;
    vector<int> best;
    CentroidDecomposition(int n)
        : n(n),
          g(n),
          sub(n),
          removed(n, false),
          path(n),
          best(n, INF) {}
    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int calcSize(int u, int p) {
        sub[u] = 1;
        for (int v : g[u]) {
            if (v == p || removed[v]) continue;
            sub[u] += calcSize(v, u);
        }
        return sub[u];
    }
    int findCentroid(int u, int p, int total) {
        for (int v : g[u]) {
            if (v == p || removed[v]) continue;
            if (sub[v] > total / 2) {
                return findCentroid(v, u, total);
            }
        }
        return u;
    }
    void collectDistances(int u, int p, int d, int centroid) {
        path[u].push_back({centroid, d});
        for (int v : g[u]) {
            if (v == p || removed[v]) continue;
            collectDistances(v, u, d + 1, centroid);
        }
    }
    void build(int entry) {
        int total = calcSize(entry, -1);
        int c = findCentroid(entry, -1, total);
        collectDistances(c, -1, 0, c);
        removed[c] = true;
        for (int v : g[c]) {
            if (!removed[v]) {
                build(v);
            }
        }
    }
    void activate(int u) {
        for (auto [c, d] : path[u]) {
            best[c] = min(best[c], d);
        }
    }
    int query(int u) const {
        int ans = INF;
        for (auto [c, d] : path[u]) {
            if (best[c] != INF) {
                ans = min(ans, best[c] + d);
            }
        }
        return ans;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    CentroidDecomposition cd(n);
    for (int i = 0; i + 1 < n; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        cd.addEdge(u, v);
    }
    cd.build(0);
    while (q--) {
        int type, u;
        cin >> type >> u;
        --u;
        if (type == 1) {
            cd.activate(u);
        } else {
            int ans = cd.query(u);
            if (ans == INF) cout << -1 << '\n';
            else cout << ans << '\n';
        }
    }
    return 0;
}