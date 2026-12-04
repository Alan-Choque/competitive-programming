#include <iostream>
#include <vector>
#include <string>

using namespace std;

void resolver() {
    int n, k, b;
    cin >> n >> k >> b;

    // Caso 1: n=1
    if (n == 1) {
        if (k == 0 && b == 0) {
            cout << "Yes\n0\n";
        } else {
            cout << "No\n";
        }
        return;
    }

    // Caso 2: k es impar
    if (k % 2 != 0) {
        cout << "No\n";
        return;
    }

    // Caso 3: b = n-2 (blob de c=2 es imposible)
    if (b == n - 2) {
        cout << "No\n";
        return;
    }

    // Caso 4: b = n-1 (Árbol)
    if (b == n - 1) {
        if (k == 2) {
            cout << "Yes\n";
            cout << n - 1 << "\n";
            for (int i = 1; i < n; ++i) {
                cout << i << " " << i + 1 << "\n";
            }
        } else {
            cout << "No\n";
        }
        return;
    }

    // Caso 5: b = 0 (Ciclo + cuerdas)
    if (b == 0) {
        // k > n es imposible, pero ya dado por las restricciones.
        cout << "Yes\n";
        vector<pair<int, int>> aristas;
        // 1. Ciclo
        for (int i = 1; i < n; ++i) {
            aristas.push_back({i, i + 1});
        }
        aristas.push_back({n, 1});
        
        // 2. Cuerdas para k
        int e = k / 2;
        for (int i = 0; i < e; ++i) {
            // Añadir (1, 3+i)
            aristas.push_back({1, 3 + i});
        }
        
        cout << aristas.size() << "\n";
        for (auto& p : aristas) {
            cout << p.first << " " << p.second << "\n";
        }
        return;
    }

    // Caso 6: 0 < b < n-2 (Blob + Hojas)
    int c = n - b; // Nodos en el blob
    if (n < 2 * b || k < 2 * b) {
        cout << "No\n";
        return;
    }

    // k >= 2b y n >= 2b y c >= 3
    cout << "Yes\n";
    vector<pair<int, int>> aristas;

    // 1. Blob (Ciclo 1..c)
    for (int i = 1; i < c; ++i) {
        aristas.push_back({i, i + 1});
    }
    aristas.push_back({c, 1});

    // 2. Hojas (Puentes c+1..n)
    for (int i = 0; i < b; ++i) {
        aristas.push_back({i + 1, c + i + 1});
    }

    // 3. Cuerdas para k > 2b
    // k_base = 2b. Necesitamos k_diff = k - 2b
    int k_diff = k - 2 * b;
    int e = k_diff / 2;
    
    // Nodos pares en el blob: b+1 ... c
    // (Asumimos que c-b >= k_diff)
    for (int i = 0; i < e; ++i) {
        // Conectar (b+1) a (b+2+i)
        // Esto es seguro si b+2+i <= c
        aristas.push_back({b + 1, b + 2 + i});
    }

    cout << aristas.size() << "\n";
    for (auto& p : aristas) {
        cout << p.first << " " << p.second << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while (t--) {
        resolver();
    }
    return 0;
}