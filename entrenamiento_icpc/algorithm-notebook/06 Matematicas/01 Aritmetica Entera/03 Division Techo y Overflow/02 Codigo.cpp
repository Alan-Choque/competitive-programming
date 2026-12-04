#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll ceil_div_nonnegative(ll a, ll b) {
    return a / b + (a % b != 0);
}
ll isqrtll(ll x) {
    ll r = sqrtl((long double)x);
    while ((__int128)(r + 1) * (r + 1) <= x) ++r;
    while ((__int128)r * r > x) --r;
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll a, b, x;
    cin >> a >> b >> x;
    cout << ceil_div_nonnegative(a, b) << '\n';
    cout << isqrtll(x) << '\n';
    return 0;
}