#include <bits/stdc++.h>
using namespace std;
const double INF = 1e100;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<double> x(n), y(n);
    for (int i = 0; i < n; ++i) {
        cin >> x[i] >> y[i];
    }
    int r = n - k;
    int FULL = 1 << k;
    auto dist = [&](int a, int b) {
        return hypot(x[a] - x[b], y[a] - y[b]);
    };
    vector<vector<double>> dSteiner(r, vector<double>(r));
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < r; ++j) {
            dSteiner[i][j] = dist(k + i, k + j);
        }
    }
    vector<vector<double>> dp(FULL, vector<double>(r, INF));
    for (int terminal = 0; terminal < k; ++terminal) {
        for (int v = 0; v < r; ++v) {
            dp[1 << terminal][v] = dist(terminal, k + v);
        }
    }
    for (int mask = 1; mask < FULL; ++mask) {
        for (int sub = (mask - 1) & mask;
             sub;
             sub = (sub - 1) & mask) {
            int other = mask ^ sub;
            if (other == 0 || sub > other) continue;
            for (int v = 0; v < r; ++v) {
                dp[mask][v] = min(
                    dp[mask][v],
                    dp[sub][v] + dp[other][v]
                );
            }
        }
        vector<double> old = dp[mask];
        for (int v = 0; v < r; ++v) {
            for (int u = 0; u < r; ++u) {
                dp[mask][v] = min(
                    dp[mask][v],
                    old[u] + dSteiner[u][v]
                );
            }
        }
    }
    double ans = *min_element(dp[FULL - 1].begin(), dp[FULL - 1].end());
    cout << fixed << setprecision(5) << ans << '\n';
}