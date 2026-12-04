#include<bits/stdc++.h>
using namespace std;
int main() {
    int n, a, b, c;
    cin >> n >> a >> b >> c;
    vector<int> dp(n + 1, -1e9);
    dp[0] = 0; // Base 0
    for (int i = 1; i <= n; ++i) {
        // cortando tam A
        if (i - a >= 0) {
            dp[i] = max(dp[i], dp[i - a] + 1);
        }
        // cortando tam B
        if (i - b >= 0) {
            dp[i] = max(dp[i], dp[i - b] + 1);
        }
        // cotrando tam C
        if (i - c >= 0) {
            dp[i] = max(dp[i], dp[i - c] + 1);
        }
    }
    cout << dp[n] << endl;
    return 0;
}
