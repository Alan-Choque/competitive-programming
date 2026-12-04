#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    vector<int> tin(n), tout(n), parent(n, -1);
    int timer = 0;
    struct Frame {
        int u, p, idx;
    };
    vector<Frame> st;
    st.push_back({0, -1, 0});
    parent[0] = 0;
    tin[0] = timer++;
    while (!st.empty()) {
        auto &f = st.back();
        if (f.idx == (int)g[f.u].size()) {
            tout[f.u] = timer - 1;
            st.pop_back();
            continue;
        }
        int v = g[f.u][f.idx++];
        if (v == f.p) continue;
        parent[v] = f.u;
        tin[v] = timer++;
        st.push_back({v, f.u, 0});
    }
    return 0;
}