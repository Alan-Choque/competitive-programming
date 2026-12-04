#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n, b;
    cin >> n >> b;
    auto before = [&](ll layer) -> i128 {
        i128 s = (i128)n - 2 * (i128)layer;
        return (i128)n * n - s * s;
    };
    ll lo = 0, hi = (n - 1) / 2;
    while (lo < hi) {
        ll mid = lo + (hi - lo + 1) / 2;
        if (before(mid) < (i128)b) lo = mid;
        else hi = mid - 1;
    }
    ll layer = lo;
    ll s = n - 2 * layer;
    ll pos = (ll)((i128)b - before(layer) - 1);
    ll r = layer + 1, c = layer + 1;
    if (s == 1) {
        cout << r << ' ' << c << '\n';
        return 0;
    }
    if (pos < s) {
        c += pos;
    } else {
        pos -= s;
        if (pos < s - 1) {
            r += 1 + pos;
            c += s - 1;
        } else {
            pos -= s - 1;
            if (pos < s - 1) {
                r += s - 1;
                c += s - 2 - pos;
            } else {
                pos -= s - 1;
                r += s - 2 - pos;
            }
        }
    }
    cout << r << ' ' << c << '\n';
}