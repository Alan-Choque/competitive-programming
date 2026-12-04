#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (1LL << 62);
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int C, V;
    cin >> C >> V;
    vector<vector<pair<int,int>>> g(C + 1);
    for (int i = 0; i < V; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    vector<array<ll,2>> dist(C + 1, {INF, INF});
    priority_queue<tuple<ll,int,int>, vector<tuple<ll,int,int>>, greater<tuple<ll,int,int>>> pq;
    dist[1][0] = 0;
    pq.push({0, 1, 0});
    while (!pq.empty()) {
        auto [d, u, p] = pq.top();
        pq.pop();
        if (d != dist[u][p]) continue;
        for (auto [v, w] : g[u]) {
            int np = p ^ 1;
            ll nd = d + w;
            if (nd < dist[v][np]) {
                dist[v][np] = nd;
                pq.push({nd, v, np});
            }
        }
    }
    if (dist[C][0] == INF) cout << -1 << '\n';
    else cout << dist[C][0] << '\n';
}