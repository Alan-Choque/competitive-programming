#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll target;
    cin >> n >> target;
    vector<ll> a(n);
    for (auto &x : a) cin >> x;
    int l = 0;
    ll sum = 0;
    int best = n + 1;
    for (int r = 0; r < n; ++r) {
        sum += a[r];
        while (l <= r && sum >= target) {
            best = min(best, r - l + 1);
            sum -= a[l++];
        }
    }
    cout << (best == n + 1 ? -1 : best) << '\n';
    return 0;
}