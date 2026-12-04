#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T, M, N;
    cin >> T >> M >> N;
    int L = N - M + 1;
    vector<ll> dp(L, 1), ndp(L, 0);
    for (int t = 1; t < T; ++t) {
        fill(ndp.begin(), ndp.end(), 0);
        for (int x = 0; x < L; ++x) {
            if (x > 0) {
                ndp[x] += dp[x - 1];
            }
            if (x + 1 < L) {
                ndp[x] += dp[x + 1];
            }
            ndp[x] %= MOD;
        }
        dp.swap(ndp);
    }
    ll ans = 0;
    for (ll ways : dp) {
        ans += ways;
        if (ans >= MOD) ans -= MOD;
    }
    cout << ans << '\n';
}