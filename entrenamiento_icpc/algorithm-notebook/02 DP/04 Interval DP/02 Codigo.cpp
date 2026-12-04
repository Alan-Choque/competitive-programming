#include <bits/stdc++.h>
using namespace std;
// Longest Palindromic Subsequence: plantilla compacta de Interval DP.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    int n = (int)s.size();
    vector<vector<int>> dp(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) {
        dp[i][i] = 1;
    }
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            dp[l][r] = max(
                dp[l + 1][r],
                dp[l][r - 1]
            );
            if (s[l] == s[r]) {
                int inside = (len == 2 ? 0 : dp[l + 1][r - 1]);
                dp[l][r] = max(dp[l][r], inside + 2);
            }
        }
    }
    cout << dp[0][n - 1] << '\n';
    return 0;
}