#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (1LL << 60);
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    vector<ll> cost(n);
    for (auto &x : cost) cin >> x;
    vector<vector<int>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> parent(n, -1), order = {0};
    parent[0] = 0;
    for (int i = 0; i < (int)order.size(); ++i) {
        int u = order[i];
        for (int v : g[u]) {
            if (parent[v] != -1) continue;
            parent[v] = u;
            order.push_back(v);
        }
    }
    vector<array<ll,2>> dp(n);
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        dp[u][1] = cost[u];
        dp[u][0] = 0;
        for (int v : g[u]) {
            if (parent[v] != u) continue;
            dp[u][1] += min(dp[v][0], dp[v][1]);
            dp[u][0] += dp[v][1];
        }
    }
    cout << min(dp[0][0], dp[0][1]) << '\n';
    return 0;
}