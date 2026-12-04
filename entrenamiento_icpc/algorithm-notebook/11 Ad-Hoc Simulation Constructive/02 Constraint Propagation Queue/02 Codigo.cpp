#include <bits/stdc++.h>
using namespace std;
// Ejemplo generico de propagacion:
// cada variable tiene una mascara de candidatos.
// Cuando queda un unico candidato, lo eliminamos de sus vecinos.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, kinds;
    cin >> n >> m >> kinds;
    vector<vector<int>> g(n);
    while (m--) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<unsigned long long> cand(n);
    for (int i = 0; i < n; ++i) {
        cin >> cand[i];
    }
    queue<int> q;
    vector<bool> processed(n, false);
    auto singleton = [](unsigned long long x) {
        return x && (x & (x - 1)) == 0;
    };
    for (int i = 0; i < n; ++i) {
        if (singleton(cand[i])) q.push(i);
    }
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        if (processed[u]) continue;
        if (!singleton(cand[u])) continue;
        processed[u] = true;
        unsigned long long chosen = cand[u];
        for (int v : g[u]) {
            if (processed[v]) continue;
            if ((cand[v] & chosen) == 0) continue;
            cand[v] &= ~chosen;
            if (cand[v] == 0) {
                cout << "CONTRADICTION\n";
                return 0;
            }
            if (singleton(cand[v])) {
                q.push(v);
            }
        }
    }
    for (auto x : cand) cout << x << ' ';
    cout << '\n';
    return 0;
}