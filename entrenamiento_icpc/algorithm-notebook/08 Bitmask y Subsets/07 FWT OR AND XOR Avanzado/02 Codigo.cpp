#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 998244353LL;
ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}
void fwt_xor(vector<ll>& a, bool invert) {
    int n = (int)a.size();
    for (int len = 1; 2 * len <= n; len <<= 1) {
        for (int i = 0; i < n; i += 2 * len) {
            for (int j = 0; j < len; ++j) {
                ll u = a[i + j];
                ll v = a[i + j + len];
                a[i + j] = (u + v) % MOD;
                a[i + j + len] = (u - v + MOD) % MOD;
            }
        }
    }
    if (invert) {
        ll invN = modpow(n, MOD - 2);
        for (ll& x : a) {
            x = x * invN % MOD;
        }
    }
}
vector<ll> xor_convolution(vector<ll> a, vector<ll> b) {
    fwt_xor(a, false);
    fwt_xor(b, false);
    for (int i = 0; i < (int)a.size(); ++i) {
        a[i] = a[i] * b[i] % MOD;
    }
    fwt_xor(a, true);
    return a;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    int SZ = 1 << n;
    vector<ll> a(SZ), b(SZ);
    for (auto &x : a) cin >> x;
    for (auto &x : b) cin >> x;
    auto c = xor_convolution(a, b);
    for (ll x : c) cout << x << ' ';
    cout << '\n';
    return 0;
}