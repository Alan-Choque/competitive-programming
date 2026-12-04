#include <bits/stdc++.h>
using namespace std;
struct TwoSAT {
    int n;
    vector<vector<int>> g, rg;
    TwoSAT(int n) : n(n), g(2 * n), rg(2 * n) {}
    // var: 0..n-1
    // value=true representa literal x
    // value=false representa literal !x
    int node(int var, bool value) const {
        return 2 * var + (value ? 0 : 1);
    }
    int neg(int literalNode) const {
        return literalNode ^ 1;
    }
    void addImplicationNode(int a, int b) {
        g[a].push_back(b);
        rg[b].push_back(a);
    }
    void addOr(int va, bool sa, int vb, bool sb) {
        int a = node(va, sa);
        int b = node(vb, sb);
        addImplicationNode(neg(a), b);
        addImplicationNode(neg(b), a);
    }
    optional<vector<bool>> solve() {
        int N = 2 * n;
        vector<bool> vis(N, false);
        vector<int> order;
        function<void(int)> dfs1 = [&](int u) {
            vis[u] = true;
            for (int v : g[u]) {
                if (!vis[v]) dfs1(v);
            }
            order.push_back(u);
        };
        for (int i = 0; i < N; ++i) {
            if (!vis[i]) dfs1(i);
        }
        vector<int> comp(N, -1);
        function<void(int,int)> dfs2 = [&](int u, int cid) {
            comp[u] = cid;
            for (int v : rg[u]) {
                if (comp[v] == -1) dfs2(v, cid);
            }
        };
        reverse(order.begin(), order.end());
        int cid = 0;
        for (int u : order) {
            if (comp[u] == -1) {
                dfs2(u, cid++);
            }
        }
        vector<bool> assignment(n);
        for (int i = 0; i < n; ++i) {
            int t = node(i, true);
            int f = node(i, false);
            if (comp[t] == comp[f]) {
                return nullopt;
            }
            assignment[i] = comp[t] > comp[f];
        }
        return assignment;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    TwoSAT sat(n);
    // Cada clausula:
    // a sa b sb
    // sa/sb = 1 => literal positivo, 0 => negado.
    while (m--) {
        int a, sa, b, sb;
        cin >> a >> sa >> b >> sb;
        --a; --b;
        sat.addOr(a, sa, b, sb);
    }
    auto ans = sat.solve();
    if (!ans) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    for (bool x : *ans) {
        cout << x << ' ';
    }
    cout << '\n';
    return 0;
}