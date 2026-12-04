#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll modpow(ll a, ll e, ll mod) {
    ll r = 1 % mod;
    while (e) {
        if (e & 1LL) {
            r = (__int128)r * a % mod;
        }
        a = (__int128)a * a % mod;
        e >>= 1LL;
    }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll a, primeMod;
    cin >> a >> primeMod;
    if (a % primeMod == 0) {
        cout << "NO INVERSE\n";
    } else {
        cout << modpow(
            (a % primeMod + primeMod) % primeMod,
            primeMod - 2,
            primeMod
        ) << '\n';
    }
    return 0;
}