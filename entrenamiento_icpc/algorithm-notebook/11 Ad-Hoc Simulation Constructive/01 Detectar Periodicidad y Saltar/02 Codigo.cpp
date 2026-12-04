#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
// Ejemplo generico:
// x_{t+1} = (a*x_t + b) mod m.
// Calculamos x_T detectando ciclo.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ull x, a, b, mod, T;
    cin >> x >> a >> b >> mod >> T;
    unordered_map<ull, ull> first;
    vector<ull> seq;
    ull t = 0;
    while (t < T && !first.count(x)) {
        first[x] = t;
        seq.push_back(x);
        x = ((__uint128_t)a * x + b) % mod;
        ++t;
    }
    if (t == T) {
        cout << x << '\n';
        return 0;
    }
    ull cycleStart = first[x];
    ull cycleLength = t - cycleStart;
    ull index =
        cycleStart
        + (T - cycleStart) % cycleLength;
    cout << seq[index] << '\n';
    return 0;
}