#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
// Ejemplo reusable: descomposicion de Zeckendorf.
// Representa n como suma de Fibonacci no consecutivos.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ull n;
    cin >> n;
    vector<ull> fib = {1, 2};
    while (true) {
        ull a = fib[fib.size() - 2];
        ull b = fib.back();
        if (ULLONG_MAX - a < b) break;
        ull c = a + b;
        if (c > n && b > n) break;
        fib.push_back(c);
    }
    vector<ull> used;
    for (int i = (int)fib.size() - 1; i >= 0; --i) {
        if (fib[i] <= n) {
            used.push_back(fib[i]);
            n -= fib[i];
        }
    }
    cout << used.size() << '\n';
    for (ull x : used) cout << x << ' ';
    cout << '\n';
    return 0;
}