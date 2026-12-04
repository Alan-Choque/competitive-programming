#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
ll extgcd(ll a, ll b, ll& x, ll& y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll x1, y1;
    ll g = extgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}
ll norm(ll x, ll mod) {
    x %= mod;
    if (x < 0) x += mod;
    return x;
}
// Merge:
// x = r1 (mod m1)
// x = r2 (mod m2)
// Returns false if impossible.
bool crt_merge(
    ll r1, ll m1,
    ll r2, ll m2,
    ll& r, ll& m
) {
    ll g = std::gcd(m1, m2);
    ll diff = r2 - r1;
    if (diff % g != 0) return false;
    ll a = m1 / g;
    ll mod = m2 / g;
    ll t = 0;
    if (mod != 1) {
        ll x, y;
        extgcd(a, mod, x, y);
        ll inv = norm(x, mod);
        ll rhs = norm(diff / g, mod);
        t = (ll)((i128)rhs * inv % mod);
    }
    i128 newMod = (i128)m1 * (m2 / g);
    i128 newR = (i128)r1 + (i128)m1 * t;
    newR %= newMod;
    if (newR < 0) newR += newMod;
    if (newMod > LLONG_MAX) {
        throw overflow_error("CRT modulus exceeds long long");
    }
    r = (ll)newR;
    m = (ll)newMod;
    return true;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int k;
    cin >> k;
    ll r = 0, m = 1;
    while (k--) {
        ll ri, mi;
        cin >> ri >> mi;
        ll nr, nm;
        if (!crt_merge(r, m, ri, mi, nr, nm)) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
        r = nr;
        m = nm;
    }
    cout << r << ' ' << m << '\n';
    return 0;
}