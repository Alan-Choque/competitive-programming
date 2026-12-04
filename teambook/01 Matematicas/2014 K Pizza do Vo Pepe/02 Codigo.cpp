#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll c;
    int n;
    cin >> c >> n;
    ll len = c / n;
    ll mn = LLONG_MAX;
    ll mx = LLONG_MIN;
    for (int i = 0; i < n; i++) {
        ll x; cin >> x;
        ll normalized = x - 1LL * i * len;
        mn = min(mn, normalized);
        mx = max(mx, normalized);
    }
    cout << (mx - mn < len ? "S\n" : "N\n");
}