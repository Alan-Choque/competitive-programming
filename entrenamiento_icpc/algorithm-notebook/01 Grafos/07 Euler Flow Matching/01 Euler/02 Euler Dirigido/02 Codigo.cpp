#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n);
    vector<int> indeg(n, 0), outdeg(n, 0);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
        ++outdeg[u];
        ++indeg[v];
    }
    int start = -1;
    int plus = 0, minus = 0;
    for (int v = 0; v < n; ++v) {
        if (outdeg[v] == indeg[v] + 1) {
            start = v;
            ++plus;
        } else if (indeg[v] == outdeg[v] + 1) {
            ++minus;
        } else if (indeg[v] != outdeg[v]) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
    }
    if (!((plus == 0 && minus == 0) ||
          (plus == 1 && minus == 1))) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    if (start == -1) {
        for (int v = 0; v < n; ++v) {
            if (outdeg[v] > 0) {
                start = v;
                break;
            }
        }
    }
    if (m == 0) {
        cout << 1 << '\n';
        return 0;
    }
    vector<int> ptr(n, 0), st, path;
    st.push_back(start);
    while (!st.empty()) {
        int u = st.back();
        if (ptr[u] == (int)g[u].size()) {
            path.push_back(u);
            st.pop_back();
        } else {
            int v = g[u][ptr[u]++];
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