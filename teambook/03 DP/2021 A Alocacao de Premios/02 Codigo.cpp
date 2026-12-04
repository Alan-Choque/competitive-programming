#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    ll R;
    cin >> N >> R;
    vector<ll> p(N);
    for (ll &x : p) cin >> x;
    for (ll x : p) {
        if (x > R) {
            cout << 0 << '\n';
            return 0;
        }
    }
    vector<ll> q(N);
    q[N - 1] = p[N - 1];
    for (int i = N - 2; i >= 0; --i) {
        q[i] = max(p[i], q[i + 1]);
    }
    vector<ll> a(N);
    for (int i = 0; i < N; ++i) {
        a[i] = R - q[i];
    }
    vector<ll> inv(N + 1, 1);
    for (int i = 2; i <= N; ++i) {
        inv[i] = MOD - (MOD / i) * inv[MOD % i] % MOD;
    }
    vector<vector<ll>> row(N);
    for (int i = 0; i < N; ++i) {
        int maxK = N - i;
        row[i].resize(maxK + 1);
        row[i][0] = 1;
        ll top = a[i] + 1;
        for (int k = 1; k <= maxK; ++k) {
            if (k > top) {
                row[i][k] = 0;
            } else {
                ll factor = (top - k + 1) % MOD;
                row[i][k] =
                    row[i][k - 1] * factor % MOD * inv[k] % MOD;
            }
        }
    }
    vector<ll> dp(N + 1, 0);
    dp[0] = 1;
    for (int n = 1; n <= N; ++n) {
        ll cur = 0;
        for (int k = 1; k <= n; ++k) {
            int choose = n - k + 1;
            ll term = dp[k - 1] * row[k - 1][choose] % MOD;
            if ((n - k) & 1) {
                cur -= term;
                if (cur < 0) cur += MOD;
            } else {
                cur += term;
                if (cur >= MOD) cur -= MOD;
            }
        }
        dp[n] = cur;
    }
    cout << dp[N] << '\n';
}