#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll lcm_safe(ll a, ll b) {
    return a / gcd(a, b) * b;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll L;
    cin >> n >> L;
    ll base = 1;
    for (int i = 0; i < n; i++) {
        ll x;
        cin >> x;
        base = lcm_safe(base, x);
    }
    ll bestT = -1;
    ll ans = 1;
    for (ll p = 1; p <= L; p++) {
        ll g = gcd(base, p);
        ll t = base / g * p;
        if (t <= L && t > bestT) {
            bestT = t;
            ans = p;
        }
    }
    cout << ans << '\n';
}