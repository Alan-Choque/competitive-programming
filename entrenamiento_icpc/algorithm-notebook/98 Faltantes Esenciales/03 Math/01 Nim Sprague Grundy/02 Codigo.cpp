#include <bits/stdc++.h>
using namespace std;
// Juego imparcial sobre un DAG.
// Cada nodo es un estado y las aristas son movimientos legales.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n);
    while (m--) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
    }
    vector<int> grundy(n, -1);
    function<int(int)> solve = [&](int u) -> int {
        if (grundy[u] != -1) {
            return grundy[u];
        }
        vector<int> values;
        for (int v : g[u]) {
            values.push_back(solve(v));
        }
        sort(values.begin(), values.end());
        values.erase(
            unique(values.begin(), values.end()),
            values.end()
        );
        int mex = 0;
        for (int x : values) {
            if (x == mex) ++mex;
            else if (x > mex) break;
        }
        return grundy[u] = mex;
    };
    int k;
    cin >> k;
    int nimXor = 0;
    while (k--) {
        int start;
        cin >> start;
        --start;
        nimXor ^= solve(start);
    }
    cout << (nimXor ? "WIN\n" : "LOSE\n");
    return 0;
}