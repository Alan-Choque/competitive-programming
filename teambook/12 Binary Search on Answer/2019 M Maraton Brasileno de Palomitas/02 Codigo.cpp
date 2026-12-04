#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, c;
    ll t;
    cin >> n >> c >> t;
    vector<ll> p(n);
    ll sum = 0;
    for (ll &x : p) {
        cin >> x;
        sum += x;
    }
    auto ok = [&](ll seconds) {
        ll cap = seconds * t;
        int used = 1;
        ll cur = 0;
        for (ll x : p) {
            if (x > cap) return false;
            if (cur + x <= cap) {
                cur += x;
            } else {
                ++used;
                cur = x;
                if (used > c) return false;
            }
        }
        return used <= c;
    };
    ll lo = 0;
    ll hi = (sum + t - 1) / t;
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (ok(mid))
            hi = mid;
        else
            lo = mid + 1;
    }
    cout << lo << '\n';
    return 0;
}
