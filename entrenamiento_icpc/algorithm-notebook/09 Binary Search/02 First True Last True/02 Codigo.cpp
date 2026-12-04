#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// Ejemplo:
// check(x) = x*x >= target.
// Buscamos la raiz cuadrada con techo.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll target;
    cin >> target;
    auto check = [&](ll x) {
        return (__int128)x * x >= target;
    };
    ll lo = 0;
    ll hi = 4000000000LL;
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (check(mid)) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    cout << lo << '\n';
    return 0;
}