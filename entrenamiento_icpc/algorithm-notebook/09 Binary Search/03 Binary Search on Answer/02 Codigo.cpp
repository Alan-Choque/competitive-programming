#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// Ejemplo generico:
// dividir el arreglo en <= K segmentos,
// minimizando la suma maxima de un segmento.
// Todos a[i] >= 0.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<ll> a(n);
    ll lo = 0;
    ll hi = 0;
    for (ll &x : a) {
        cin >> x;
        lo = max(lo, x);
        hi += x;
    }
    auto can = [&](ll limit) {
        int groups = 1;
        ll cur = 0;
        for (ll x : a) {
            if (cur + x <= limit) {
                cur += x;
            } else {
                ++groups;
                cur = x;
            }
        }
        return groups <= k;
    };
    while (lo < hi) {
        ll mid = lo + (hi - lo) / 2;
        if (can(mid)) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    cout << lo << '\n';
    return 0;
}