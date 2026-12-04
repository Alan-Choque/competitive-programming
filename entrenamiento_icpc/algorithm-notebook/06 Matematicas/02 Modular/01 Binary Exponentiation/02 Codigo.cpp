#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using u128 = __uint128_t;
ull mul_mod(ull a, ull b, ull mod) {
    return (u128)a * b % mod;
}
ull modpow(ull a, ull e, ull mod) {
    ull r = 1 % mod;
    while (e) {
        if (e & 1ULL) {
            r = mul_mod(r, a, mod);
        }
        a = mul_mod(a, a, mod);
        e >>= 1ULL;
    }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ull a, e, mod;
    cin >> a >> e >> mod;
    cout << modpow(a, e, mod) << '\n';
    return 0;
}