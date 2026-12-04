#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> g(n), rg(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
        rg[v].push_back(u);
    }
    vector<char> vis(n, 0);
    vector<int> order;
    order.reserve(n);
    for (int s = 0; s < n; ++s) {
        if (vis[s]) continue;
        vector<pair<int,int>> st;
        st.push_back({s, 0});
        vis[s] = 1;
        while (!st.empty()) {
            int u = st.back().first;
            int &i = st.back().second;
            if (i < (int)g[u].size()) {
                int v = g[u][i++];
                if (!vis[v]) {
                    vis[v] = 1;
                    st.push_back({v, 0});
                }
            } else {
                order.push_back(u);
                st.pop_back();
            }
        }
    }
    vector<int> comp(n, -1);
    int cc = 0;
    for (int it = n - 1; it >= 0; --it) {
        int s = order[it];
        if (comp[s] != -1) continue;
        stack<int> st;
        st.push(s);
        comp[s] = cc;
        while (!st.empty()) {
            int u = st.top();
            st.pop();
            for (int v : rg[u]) {
                if (comp[v] == -1) {
                    comp[v] = cc;
                    st.push(v);
                }
            }
        }
        ++cc;
    }
    if (cc == 1) {
        cout << 0 << '\n';
        return 0;
    }
    vector<int> in(cc, 0), out(cc, 0);
    for (int u = 0; u < n; ++u) {
        for (int v : g[u]) {
            if (comp[u] != comp[v]) {
                out[comp[u]] = 1;
                in[comp[v]] = 1;
            }
        }
    }
    int sources = 0, sinks = 0;
    for (int c = 0; c < cc; ++c) {
        if (!in[c]) ++sources;
        if (!out[c]) ++sinks;
    }
    cout << max(sources, sinks) << '\n';
}