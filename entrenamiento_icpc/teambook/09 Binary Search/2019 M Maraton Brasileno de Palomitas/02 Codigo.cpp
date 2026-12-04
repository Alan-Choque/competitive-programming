#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, C;
    ll T;
    cin >> N >> C >> T;
    vector<ll> p(N);
    ll total = 0;
    for (ll &x : p) {
        cin >> x;
        total += x;
    }
    auto possible = [&](ll seconds) {
        ll limit = seconds * T;
        int groups = 1;
        ll current = 0;
        for (ll x : p) {
            if (x > limit) {
                return false;
            }
            if (current + x <= limit) {
                current += x;
            } else {
                ++groups;
                current = x;
                if (groups > C) {
                    return false;
                }
            }
        }
        return groups <= C;
    };
    ll lo = 0;
    ll hi = (total + T - 1) / T;
    while (lo < hi) {
        ll mid = (lo + hi) / 2;
        if (possible(mid)) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    cout << lo << '\n';
}