#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> vis(n, 0);
    for (int s = 0; s < n; ++s) {
        if (vis[s]) continue;
        stack<int> st;
        st.push(s);
        vis[s] = 1;
        while (!st.empty()) {
            int u = st.top();
            st.pop();
            for (int v : g[u]) {
                if (vis[v]) continue;
                vis[v] = 1;
                st.push(v);
            }
        }
    }
    return 0;
}