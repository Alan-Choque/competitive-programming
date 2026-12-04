#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MOD = 998244353;
const int G = 3;
int modpow(ll a, ll e) {
    ll r = 1;
    a %= MOD;
    if (a < 0) a += MOD;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return (int)r;
}
void ntt(vector<int>& a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = modpow(G, (MOD - 1) / len);
        if (invert) wlen = modpow(wlen, MOD - 2);
        for (int i = 0; i < n; i += len) {
            ll w = 1;
            for (int j = 0; j < len / 2; j++) {
                int u = a[i + j];
                int v = (int)(a[i + j + len / 2] * w % MOD);
                int x = u + v;
                if (x >= MOD) x -= MOD;
                a[i + j] = x;
                x = u - v;
                if (x < 0) x += MOD;
                a[i + j + len / 2] = x;
                w = w * wlen % MOD;
            }
        }
    }
    if (invert) {
        int inv_n = modpow(n, MOD - 2);
        for (int& x : a) x = (int)((ll)x * inv_n % MOD);
    }
}
vector<int> convolution(vector<int> a, vector<int> b) {
    if (a.empty() || b.empty()) return {};
    int need = (int)a.size() + (int)b.size() - 1;
    int n = 1;
    while (n < need) n <<= 1;
    a.resize(n);
    b.resize(n);
    ntt(a, false);
    ntt(b, false);
    for (int i = 0; i < n; i++) {
        a[i] = (int)((ll)a[i] * b[i] % MOD);
    }
    ntt(a, true);
    a.resize(need);
    return a;
}
vector<int> shift_poly(const vector<int>& a, int c,
                       const vector<int>& fac,
                       const vector<int>& ifac) {
    int n = (int)a.size() - 1;
    vector<int> A(n + 1), B(n + 1);
    for (int i = 0; i <= n; i++) {
        A[n - i] = (int)((ll)a[i] * fac[i] % MOD);
    }
    ll pw = 1;
    int cc = c % MOD;
    if (cc < 0) cc += MOD;
    for (int i = 0; i <= n; i++) {
        B[i] = (int)(pw * ifac[i] % MOD);
        pw = pw * cc % MOD;
    }
    vector<int> C = convolution(A, B);
    vector<int> res(n + 1);
    for (int j = 0; j <= n; j++) {
        res[j] = (int)((ll)C[n - j] * ifac[j] % MOD);
    }
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> t(n + 1), p(n + 1);
    for (int& x : t) cin >> x;
    for (int& x : p) cin >> x;
    vector<int> fac(n + 1), ifac(n + 1);
    fac[0] = 1;
    for (int i = 1; i <= n; i++) {
        fac[i] = (int)((ll)fac[i - 1] * i % MOD);
    }
    ifac[n] = modpow(fac[n], MOD - 2);
    for (int i = n; i >= 1; i--) {
        ifac[i - 1] = (int)((ll)ifac[i] * i % MOD);
    }
    vector<int> a = shift_poly(t, k, fac, ifac);
    vector<int> b = shift_poly(p, -k, fac, ifac);
    for (int i = 0; i <= n; i++) {
        int ans = a[i] + b[i];
        if (ans >= MOD) ans -= MOD;
        if (i) cout << ' ';
        cout << ans;
    }
    cout << '\n';
}