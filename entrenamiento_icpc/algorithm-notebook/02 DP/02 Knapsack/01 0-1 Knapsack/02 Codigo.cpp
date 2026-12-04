#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, W;
    cin >> n >> W;
    vector<int> weight(n);
    vector<ll> value(n);
    for (int i = 0; i < n; ++i) {
        cin >> weight[i] >> value[i];
    }
    vector<ll> dp(W + 1, 0);
    for (int i = 0; i < n; ++i) {
        for (int c = W; c >= weight[i]; --c) {
            dp[c] = max(
                dp[c],
                dp[c - weight[i]] + value[i]
            );
        }
    }
    cout << *max_element(dp.begin(), dp.end()) << '\n';
    return 0;
}