#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<ll> cost(n + 1);
    for (int i = 1; i <= n; ++i) {
        cin >> cost[i];
    }
    vector<ll> dp(n + 1, 0);
    deque<int> dq;
    dp[0] = 0;
    dq.push_back(0);
    for (int i = 1; i <= n; ++i) {
        while (!dq.empty() && dq.front() < i - k) {
            dq.pop_front();
        }
        dp[i] = dp[dq.front()] + cost[i];
        while (!dq.empty() && dp[dq.back()] >= dp[i]) {
            dq.pop_back();
        }
        dq.push_back(i);
    }
    cout << dp[n] << '\n';
    return 0;
}