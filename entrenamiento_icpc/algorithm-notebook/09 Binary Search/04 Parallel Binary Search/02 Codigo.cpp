#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// Ejemplo:
// N posiciones reciben actualizaciones puntuales acumulativas.
// Para cada posicion i queremos el primer tiempo cuando value[i] >= need[i].
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<ll> need(n);
    for (auto &x : need) cin >> x;
    vector<int> pos(q + 1);
    vector<ll> add(q + 1);
    for (int t = 1; t <= q; ++t) {
        cin >> pos[t] >> add[t];
        --pos[t];
    }
    vector<int> lo(n, 1), hi(n, q + 1);
    vector<vector<int>> bucket(q + 1);
    vector<ll> cur(n, 0);
    bool changed = true;
    while (changed) {
        changed = false;
        for (int t = 1; t <= q; ++t) {
            bucket[t].clear();
        }
        for (int i = 0; i < n; ++i) {
            if (lo[i] < hi[i]) {
                changed = true;
                int mid = (lo[i] + hi[i]) / 2;
                if (mid <= q) {
                    bucket[mid].push_back(i);
                }
            }
        }
        if (!changed) break;
        fill(cur.begin(), cur.end(), 0);
        for (int t = 1; t <= q; ++t) {
            cur[pos[t]] += add[t];
            for (int i : bucket[t]) {
                if (cur[i] >= need[i]) {
                    hi[i] = t;
                } else {
                    lo[i] = t + 1;
                }
            }
        }
    }
    for (int i = 0; i < n; ++i) {
        cout << (lo[i] == q + 1 ? -1 : lo[i]) << '\n';
    }
    return 0;
}