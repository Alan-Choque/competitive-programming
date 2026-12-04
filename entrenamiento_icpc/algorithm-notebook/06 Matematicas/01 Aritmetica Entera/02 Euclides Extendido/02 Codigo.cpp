#include <bits/stdc++.h>
using namespace std;
using ll = long long;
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
optional<ll> modInverse(ll a, ll mod) {
    ll x, y;
    ll g = extgcd(a, mod, x, y);
    if (g != 1) return nullopt;
    x %= mod;
    if (x < 0) x += mod;
    return x;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll a, mod;
    cin >> a >> mod;
    auto inv = modInverse(a, mod);
    if (!inv) cout << "NO INVERSE\n";
    else cout << *inv << '\n';
    return 0;
}