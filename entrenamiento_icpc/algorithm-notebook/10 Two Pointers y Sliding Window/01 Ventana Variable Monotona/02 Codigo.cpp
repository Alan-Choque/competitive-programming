#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// Subarray mas largo con suma <= limit.
// Requiere a[i] >= 0.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll limit;
    cin >> n >> limit;
    vector<ll> a(n);
    for (auto &x : a) cin >> x;
    int l = 0;
    ll sum = 0;
    int best = 0;
    for (int r = 0; r < n; ++r) {
        sum += a[r];
        while (l <= r && sum > limit) {
            sum -= a[l++];
        }
        best = max(best, r - l + 1);
    }
    cout << best << '\n';
    return 0;
}