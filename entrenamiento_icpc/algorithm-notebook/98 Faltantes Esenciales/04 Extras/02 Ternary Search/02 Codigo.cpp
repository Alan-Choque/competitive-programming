#include <bits/stdc++.h>
using namespace std;
// Ejemplo generico:
// minimizar una funcion unimodal sobre [L,R].
long double f(long double x) {
    // Reemplazar por la funcion del problema.
    return (x - 3.0L) * (x - 3.0L) + 5.0L;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long double L, R;
    cin >> L >> R;
    for (int it = 0; it < 150; ++it) {
        long double m1 = L + (R - L) / 3.0L;
        long double m2 = R - (R - L) / 3.0L;
        if (f(m1) < f(m2)) {
            R = m2;
        } else {
            L = m1;
        }
    }
    long double x = (L + R) / 2.0L;
    cout << fixed << setprecision(15)
         << (double)x << ' '
         << (double)f(x) << '\n';
    return 0;
}