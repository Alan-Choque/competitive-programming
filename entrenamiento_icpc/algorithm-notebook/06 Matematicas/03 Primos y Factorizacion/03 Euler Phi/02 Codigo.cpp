#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll phi(ll n) {
    ll result = n;
    for (ll p = 2; (__int128)p * p <= n; ++p) {
        if (n % p != 0) continue;
        while (n % p == 0) {
            n /= p;
        }
        result -= result / p;
    }
    if (n > 1) {
        result -= result / n;
    }
    return result;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long n;
    cin >> n;
    cout << phi(n) << '\n';
    return 0;
}