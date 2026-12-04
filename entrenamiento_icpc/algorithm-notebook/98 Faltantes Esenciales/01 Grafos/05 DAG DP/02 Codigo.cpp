#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll NEG = -(1LL << 60);
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, s;
    cin >> n >> m >> s;
    --s;
    vector<vector<pair<int,ll>>> g(n);
    vector<int> indeg(n, 0);
    while (m--) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        --u; --v;
        g[u].push_back({v, w});
        ++indeg[v];
    }
    queue<int> q;
    for (int i = 0; i < n; ++i) {
        if (indeg[i] == 0) q.push(i);
    }
    vector<int> topo;
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        topo.push_back(u);
        for (auto [v, w] : g[u]) {
            if (--indeg[v] == 0) {
                q.push(v);
            }
        }
    }
    if ((int)topo.size() != n) {
        cout << "NOT A DAG\n";
        return 0;
    }
    vector<ll> dp(n, NEG);
    dp[s] = 0;
    for (int u : topo) {
        if (dp[u] == NEG) continue;
        for (auto [v, w] : g[u]) {
            dp[v] = max(dp[v], dp[u] + w);
        }
    }
    for (ll x : dp) {
        if (x == NEG) cout << "-INF ";
        else cout << x << ' ';
    }
    cout << '\n';
    return 0;
}