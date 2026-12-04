#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (1LL << 60);
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int h, w;
    cin >> h >> w;
    vector<vector<ll>> a(h, vector<ll>(w));
    for (auto &row : a) {
        for (auto &x : row) cin >> x;
    }
    vector<ll> dp(w, INF);
    dp[0] = 0;
    for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j) {
            ll best = dp[j];
            if (j > 0) {
                best = min(best, dp[j - 1]);
            }
            dp[j] = best + a[i][j];
        }
    }
    cout << dp[w - 1] << '\n';
    return 0;
}