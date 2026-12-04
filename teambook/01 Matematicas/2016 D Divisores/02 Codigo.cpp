#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll A, B, C, D;
    cin >> A >> B >> C >> D;
    vector<ll> divs;
    for (ll i = 1; i * i <= C; i++) {
        if (C % i == 0) {
            divs.push_back(i);
            if (i * i != C) divs.push_back(C / i);
        }
    }
    sort(divs.begin(), divs.end());
    for (ll n : divs) {
        if (n % A != 0) continue;
        if (n % B == 0) continue;
        if (D % n == 0) continue;
        cout << n << '\n';
        return 0;
    }
    cout << -1 << '\n';
}