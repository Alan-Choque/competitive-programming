#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (1LL << 62);
struct Edge {
    int u, v;
    ll w;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, s;
    cin >> n >> m >> s;
    --s;
    vector<Edge> edges(m);
    for (auto &e : edges) {
        cin >> e.u >> e.v >> e.w;
        --e.u; --e.v;
    }
    vector<ll> dist(n, INF);
    dist[s] = 0;
    for (int it = 0; it < n - 1; ++it) {
        bool changed = false;
        for (auto e : edges) {
            if (dist[e.u] == INF) continue;
            ll nd;
            if (e.w > 0 && dist[e.u] > INF - e.w) {
                nd = INF;
            } else if (e.w < 0 && dist[e.u] < -INF - e.w) {
                nd = -INF;
            } else {
                nd = dist[e.u] + e.w;
            }
            if (nd < dist[e.v]) {
                dist[e.v] = max(-INF, nd);
                changed = true;
            }
        }
        if (!changed) break;
    }
    bool negativeCycle = false;
    for (auto e : edges) {
        if (dist[e.u] == INF) continue;
        if ((__int128)dist[e.u] + e.w < dist[e.v]) {
            negativeCycle = true;
            break;
        }
    }
    cout << (negativeCycle ? "NEGATIVE CYCLE\n" : "NO NEGATIVE CYCLE\n");
    for (ll d : dist) {
        if (d == INF) cout << "INF ";
        else cout << d << ' ';
    }
    cout << '\n';
    return 0;
}