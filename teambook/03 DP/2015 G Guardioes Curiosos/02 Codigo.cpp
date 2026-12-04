#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    if (n <= 2) {
        cout << 1 << '\n';
        return 0;
    }
    int m = n - 2;
    vector<vector<ll>> C(m + 1, vector<ll>(m + 1, 0));
    for (int i = 0; i <= m; ++i) {
        C[i][0] = C[i][i] = 1;
        for (int j = 1; j < i; ++j) {
            C[i][j] = (C[i - 1][j - 1] + C[i - 1][j]) % MOD;
        }
    }
    vector<ll> dp(m + 1, 0), ndp(m + 1, 0);
    dp[0] = 1;
    for (int v = 0; v < n; ++v) {
        fill(ndp.begin(), ndp.end(), 0);
        for (int used = 0; used <= m; ++used) {
            if (dp[used] == 0) continue;
            int lim = min(k - 1, m - used);
            for (int cnt = 0; cnt <= lim; ++cnt) {
                ll ways = C[used + cnt][cnt];
                ndp[used + cnt] =
                    (ndp[used + cnt] + dp[used] * ways) % MOD;
            }
        }
        dp.swap(ndp);
    }
    cout << dp[m] << '\n';
}