#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Lucas {
    int p;
    vector<ll> fact, ifact;
    Lucas(int prime) : p(prime), fact(p), ifact(p) {
        fact[0] = 1;
        for (int i = 1; i < p; ++i) {
            fact[i] = fact[i - 1] * i % p;
        }
        ifact[p - 1] = modpow(fact[p - 1], p - 2);
        for (int i = p - 1; i >= 1; --i) {
            ifact[i - 1] = ifact[i] * i % p;
        }
    }
    ll modpow(ll a, ll e) const {
        ll r = 1;
        while (e) {
            if (e & 1) r = r * a % p;
            a = a * a % p;
            e >>= 1;
        }
        return r;
    }
    ll smallC(int n, int k) const {
        if (k < 0 || k > n) return 0;
        return fact[n]
            * ifact[k] % p
            * ifact[n - k] % p;
    }
    ll C(unsigned long long n, unsigned long long k) const {
        if (k > n) return 0;
        ll ans = 1;
        while (n > 0 || k > 0) {
            int ni = n % p;
            int ki = k % p;
            if (ki > ni) return 0;
            ans = ans * smallC(ni, ki) % p;
            n /= p;
            k /= p;
        }
        return ans;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int p, q;
    cin >> p >> q;
    Lucas lucas(p);
    while (q--) {
        unsigned long long n, k;
        cin >> n >> k;
        cout << lucas.C(n, k) << '\n';
    }
    return 0;
}