#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Interval {
    int start, finish;
    ll value;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Interval> a(n);
    for (auto &x : a) {
        cin >> x.start >> x.finish >> x.value;
    }
    sort(a.begin(), a.end(), [](const Interval& x, const Interval& y) {
        if (x.finish != y.finish) return x.finish < y.finish;
        return x.start < y.start;
    });
    vector<int> finishes(n);
    for (int i = 0; i < n; ++i) {
        finishes[i] = a[i].finish;
    }
    vector<ll> dp(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        // Permite finish <= start.
        int p = upper_bound(
            finishes.begin(),
            finishes.begin() + i,
            a[i].start
        ) - finishes.begin();
        dp[i + 1] = max(
            dp[i],
            dp[p] + a[i].value
        );
    }
    cout << dp[n] << '\n';
    return 0;
}