#include <bits/stdc++.h>
using namespace std;
// Ejemplo:
// Desde estado r > 0, avanzamos uniformemente 1..K.
// Queremos pasos esperados para llegar a 0 o menos.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<long double> E(n + 1, 0.0L);
    vector<long double> pref(n + 1, 0.0L);
    for (int r = 1; r <= n; ++r) {
        int l = max(1, r - k);
        int rr = r - 1;
        long double sum = 0.0L;
        if (l <= rr) {
            sum = pref[rr] - pref[l - 1];
        }
        E[r] = 1.0L + sum / (long double)k;
        pref[r] = pref[r - 1] + E[r];
    }
    cout << fixed << setprecision(10)
         << (double)E[n] << '\n';
    return 0;
}