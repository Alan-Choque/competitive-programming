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
    vector<ll> best(n, INF);
    vector<char> used(n, false);
    priority_queue<
        pair<ll,int>,
        vector<pair<ll,int>>,
        greater<pair<ll,int>>
    > pq;
    best[0] = 0;
    pq.push({0, 0});
    ll cost = 0;
    int taken = 0;
    while (!pq.empty()) {
        auto [w, u] = pq.top();
        pq.pop();
        if (used[u]) continue;
        used[u] = true;
        cost += w;
        ++taken;
        for (auto [v, ew] : g[u]) {
            if (used[v] || ew >= best[v]) continue;
            best[v] = ew;
            pq.push({ew, v});
        }
    }
    if (taken != n) cout << "IMPOSSIBLE\n";
    else cout << cost << '\n';
    return 0;
}