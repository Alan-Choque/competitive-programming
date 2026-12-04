#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> color(n);
    for (int &x : color) cin >> x;
    vector<vector<int>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> parent(n, -1), order = {0};
    parent[0] = 0;
    for (int i = 0; i < (int)order.size(); ++i) {
        int u = order[i];
        for (int v : g[u]) {
            if (parent[v] != -1) continue;
            parent[v] = u;
            order.push_back(v);
        }
    }
    vector<unordered_map<int,int>*> mp(n, nullptr);
    for (int i = n - 1; i >= 0; --i) {
        int u = order[i];
        mp[u] = new unordered_map<int,int>();
        (*mp[u])[color[u]]++;
        for (int v : g[u]) {
            if (parent[v] != u) continue;
            if (mp[u]->size() < mp[v]->size()) {
                swap(mp[u], mp[v]);
            }
            for (auto [c, cnt] : *mp[v]) {
                (*mp[u])[c] += cnt;
            }
            delete mp[v];
            mp[v] = nullptr;
        }
        // Ejemplo: cantidad de colores distintos en el subarbol de u
        int distinct = (int)mp[u]->size();
        (void)distinct;
    }
    delete mp[0];
    return 0;
}