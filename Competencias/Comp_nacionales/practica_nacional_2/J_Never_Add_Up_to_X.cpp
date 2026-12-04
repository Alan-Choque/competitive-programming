#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);

    int n;
    long long X;
    if (!(cin >> n >> X)) return 0;

    vector<long long> a(n);
    for (int i = 0; i < n; ++i) cin >> a[i];

    // Conteo de frecuencias
    unordered_map<long long, int> cnt;
    cnt.reserve(n * 2);
    for (auto v : a) cnt[v]++;

    // Max-heap: (frecuencia, valor)
    priority_queue<pair<int, long long>> pq;
    for (auto &p : cnt) pq.push({p.second, p.first});

    vector<long long> res;
    res.reserve(n);

    while (!pq.empty()) {
        auto [f1, v1] = pq.top(); pq.pop();

        long long prohibido = res.empty() ? LLONG_MIN : (X - res.back());

        if (res.empty() || v1 != prohibido) {
            // Podemos usar v1
            res.push_back(v1);
            if (--f1 > 0) pq.push({f1, v1});
            continue;
        }

        // v1 está prohibido en este paso: intentamos con el siguiente
        if (pq.empty()) {
            // Sólo queda el prohibido. Intento de "arreglo local" con swap de los dos últimos
            if (res.size() >= 2) {
                long long b = res.back();               // último
                long long a_prev = res[res.size() - 2]; // penúltimo
                bool ok = true;
                if (res.size() >= 3 && res[res.size() - 3] + b == X) ok = false; // vecino izquierdo del penúltimo con el nuevo "último" tras swap
                if (b + a_prev == X) ok = false;                                  // chequear que el swap no cree suma X
                if (a_prev + v1 == X) ok = false;                                  // y que luego podamos poner v1

                if (ok) {
                    // Swap de los dos últimos: ... a_prev, b  ->  ... b, a_prev
                    res[res.size() - 1] = a_prev;
                    res[res.size() - 2] = b;

                    // Ahora último = a_prev y a_prev + v1 != X
                    res.push_back(v1);
                    if (--f1 > 0) pq.push({f1, v1});
                    continue;
                }
            }

            cout << "*";
            return 0;
        }

        // Hay otro candidato disponible
        auto [f2, v2] = pq.top(); pq.pop();
        // v2 no puede ser el prohibido (solo hay un valor prohibido por paso)
        res.push_back(v2);
        if (--f2 > 0) pq.push({f2, v2});

        // Devolvemos v1 a la heap
        pq.push({f1, v1});
    }

    // (Opcional) verificación en O(n)
    for (int i = 1; i < n; ++i) {
        if (res[i - 1] + res[i] == X) {
            cout << "*";
            return 0;
        }
    }

    for (auto v : res) cout << v << ' ';
    cout << '\n';
    return 0;
}
