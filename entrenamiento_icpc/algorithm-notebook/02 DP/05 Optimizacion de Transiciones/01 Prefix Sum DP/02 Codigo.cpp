#include <bits/stdc++.h>
using namespace std;
const long long MOD = 1000000007LL;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<long long> dp(n + 1, 0);
    vector<long long> pref(n + 1, 0);
    dp[0] = 1;
    pref[0] = 1;
    for (int i = 1; i <= n; ++i) {
        int l = max(0, i - k);
        int r = i - 1;
        dp[i] = pref[r];
        if (l > 0) {
            dp[i] -= pref[l - 1];
            if (dp[i] < 0) dp[i] += MOD;
        }
        pref[i] = pref[i - 1] + dp[i];
        if (pref[i] >= MOD) {
            pref[i] -= MOD;
        }
    }
    cout << dp[n] << '\n';
    return 0;
}