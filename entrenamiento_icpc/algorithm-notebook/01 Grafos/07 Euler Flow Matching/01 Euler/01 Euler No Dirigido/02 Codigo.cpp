#include <bits/stdc++.h>
using namespace std;
struct Edge {
    int to, id;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<Edge>> g(n);
    vector<int> degree(n, 0);
    for (int id = 0; id < m; ++id) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back({v, id});
        g[v].push_back({u, id});
        ++degree[u];
        ++degree[v];
    }
    int start = -1;
    vector<int> odd;
    for (int v = 0; v < n; ++v) {
        if (degree[v] > 0 && start == -1) start = v;
        if (degree[v] & 1) odd.push_back(v);
    }
    if (!(odd.size() == 0 || odd.size() == 2)) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    if (odd.size() == 2) start = odd[0];
    if (m == 0) {
        cout << 1 << '\n';
        return 0;
    }
    vector<int> ptr(n, 0), used(m, 0);
    vector<int> st, path;
    st.push_back(start);
    while (!st.empty()) {
        int u = st.back();
        while (ptr[u] < (int)g[u].size() &&
               used[g[u][ptr[u]].id]) {
            ++ptr[u];
        }
        if (ptr[u] == (int)g[u].size()) {
            path.push_back(u);
            st.pop_back();
        } else {
            auto [v, id] = g[u][ptr[u]++];
            if (used[id]) continue;
            used[id] = 1;
            st.push_back(v);
        }
    }
    if ((int)path.size() != m + 1) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    reverse(path.begin(), path.end());
    for (int v : path) cout << v + 1 << ' ';
    cout << '\n';
    return 0;
}