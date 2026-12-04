#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<ll> value(n);
    for (auto &x : value) cin >> x;
    vector<vector<int>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> parent(n, -1), order;
    parent[0] = 0;
    order.push_back(0);
    for (int i = 0; i < (int)order.size(); ++i) {
        int u = order[i];
        for (int v : g[u]) {
            if (parent[v] != -1) continue;
            parent[v] = u;
            order.push_back(v);
        }
    }
    vector<ll> sub = value;
    for (int i = n - 1; i > 0; --i) {
        int u = order[i];
        sub[parent[u]] += sub[u];
    }
    return 0;
}