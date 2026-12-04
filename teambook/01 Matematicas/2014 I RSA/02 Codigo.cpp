#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
ll egcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll x1, y1;
    ll g = egcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}
ll modpow(ll a, ll e, ll mod) {
    ll r = 1 % mod;
    while (e) {
        if (e & 1) r = (ll)((i128)r * a % mod);
        a = (ll)((i128)a * a % mod);
        e >>= 1;
    }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n, e, c;
    cin >> n >> e >> c;
    ll p = -1;
    for (ll d = 3; d * d <= n; d += 2) {
        if (n % d == 0) {
            p = d;
            break;
        }
    }
    ll q = n / p;
    ll phi = (p - 1) * (q - 1);
    ll x, y;
    egcd(e, phi, x, y);
    ll secret = x % phi;
    if (secret < 0) secret += phi;
    cout << modpow(c, secret, n) << '\n';
}