#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, W;
    cin >> n >> W;
    vector<ll> dp(W + 1, 0);
    for (int i = 0; i < n; ++i) {
        int weight, count;
        ll value;
        cin >> weight >> value >> count;
        for (int take = 1; count > 0; take <<= 1) {
            int use = min(take, count);
            count -= use;
            int w = weight * use;
            ll v = value * use;
            for (int cap = W; cap >= w; --cap) {
                dp[cap] = max(
                    dp[cap],
                    dp[cap - w] + v
                );
            }
        }
    }
    cout << *max_element(dp.begin(), dp.end()) << '\n';
    return 0;
}