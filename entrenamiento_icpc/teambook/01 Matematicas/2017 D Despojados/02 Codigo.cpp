#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n;
    cin >> n;
    int r = 0;
    ll x = n;
    for (ll p = 2; p * p <= x; p++) {
        if (x % p != 0) continue;
        r++;
        while (x % p == 0) x /= p;
    }
    if (x > 1) r++;
    ll ans = (1LL << r) - r - 1;
    cout << ans << '\n';
}