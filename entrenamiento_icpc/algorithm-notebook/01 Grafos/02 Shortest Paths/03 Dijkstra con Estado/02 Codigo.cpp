#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (1LL << 62);
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<pair<int,ll>>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        --u; --v;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    vector<array<ll,2>> dist(n, {INF, INF});
    using State = tuple<ll,int,int>;
    priority_queue<State, vector<State>, greater<State>> pq;
    dist[0][0] = 0;
    pq.push({0, 0, 0});
    while (!pq.empty()) {
        auto [d, u, parity] = pq.top();
        pq.pop();
        if (d != dist[u][parity]) continue;
        for (auto [v, w] : g[u]) {
            int np = parity ^ 1;
            ll nd = d + w;
            if (nd >= dist[v][np]) continue;
            dist[v][np] = nd;
            pq.push({nd, v, np});
        }
    }
    if (dist[n - 1][0] == INF) cout << -1 << '\n';
    else cout << dist[n - 1][0] << '\n';
    return 0;
}