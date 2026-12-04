#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}
struct Combinatorics {
    vector<ll> fact, ifact;
    Combinatorics(int n) {
        fact.resize(n + 1);
        ifact.resize(n + 1);
        fact[0] = 1;
        for (int i = 1; i <= n; ++i) {
            fact[i] = fact[i - 1] * i % MOD;
        }
        ifact[n] = modpow(fact[n], MOD - 2);
        for (int i = n; i >= 1; --i) {
            ifact[i - 1] = ifact[i] * i % MOD;
        }
    }
    ll C(int n, int k) const {
        if (k < 0 || k > n) return 0;
        return fact[n]
            * ifact[k] % MOD
            * ifact[n - k] % MOD;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    Combinatorics comb(n);
    while (q--) {
        int a, b;
        cin >> a >> b;
        cout << comb.C(a, b) << '\n';
    }
    return 0;
}