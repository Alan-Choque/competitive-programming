#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> color(n);
    vector<int> total(n + 1, 0);
    for (int &x : color) {
        cin >> x;
        ++total[x];
    }
    if (n == 1) {
        cout << '\n';
        return 0;
    }
    vector<vector<pair<int,int>>> g(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }
    vector<int> parent(n, -1), pedge(n, -1), order;
    order.reserve(n);
    stack<int> st;
    st.push(0);
    parent[0] = 0;
    while (!st.empty()) {
        int u = st.top();
        st.pop();
        order.push_back(u);
        for (auto [v, id] : g[u]) {
            if (parent[v] != -1) continue;
            parent[v] = u;
            pedge[v] = id;
            st.push(v);
        }
    }
    vector<unordered_map<int,int>> mp(n);
    vector<ll> score(n, 0), ans(n - 1, 0);
    auto contribution = [&](int c, int x) -> ll {
        return 1LL * x * (total[c] - x);
    };
    for (int oi = n - 1; oi >= 0; --oi) {
        int u = order[oi];
        int big = -1;
        for (auto [v, id] : g[u]) {
            if (parent[v] == u) {
                if (big == -1 || mp[v].size() > mp[big].size()) {
                    big = v;
                }
            }
        }
        if (big != -1) {
            mp[u].swap(mp[big]);
            score[u] = score[big];
        }
        {
            int c = color[u];
            int old = 0;
            auto it = mp[u].find(c);
            if (it != mp[u].end()) old = it->second;
            score[u] -= contribution(c, old);
            int now = old + 1;
            mp[u][c] = now;
            score[u] += contribution(c, now);
        }
        for (auto [v, id] : g[u]) {
            if (parent[v] != u || v == big) continue;
            for (auto [c, x] : mp[v]) {
                int old = 0;
                auto it = mp[u].find(c);
                if (it != mp[u].end()) old = it->second;
                score[u] -= contribution(c, old);
                int now = old + x;
                mp[u][c] = now;
                score[u] += contribution(c, now);
            }
        }
        if (u != 0) {
            ans[pedge[u]] = score[u];
        }
    }
    for (int i = 0; i < n - 1; ++i) {
        if (i) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
}