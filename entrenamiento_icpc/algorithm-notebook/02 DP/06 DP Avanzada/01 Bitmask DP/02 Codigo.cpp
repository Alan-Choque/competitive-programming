#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (1LL << 60);
// TSP clasico:
// dp[mask][u] = costo minimo para visitar mask y terminar en u.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<ll>> cost(n, vector<ll>(n));
    for (auto &row : cost) {
        for (auto &x : row) cin >> x;
    }
    int FULL = 1 << n;
    vector<vector<ll>> dp(
        FULL,
        vector<ll>(n, INF)
    );
    dp[1][0] = 0;
    for (int mask = 0; mask < FULL; ++mask) {
        for (int u = 0; u < n; ++u) {
            if (!(mask >> u & 1)) continue;
            if (dp[mask][u] == INF) continue;
            for (int v = 0; v < n; ++v) {
                if (mask >> v & 1) continue;
                int nmask = mask | (1 << v);
                dp[nmask][v] = min(
                    dp[nmask][v],
                    dp[mask][u] + cost[u][v]
                );
            }
        }
    }
    ll ans = INF;
    for (int u = 0; u < n; ++u) {
        ans = min(
            ans,
            dp[FULL - 1][u] + cost[u][0]
        );
    }
    cout << ans << '\n';
    return 0;
}