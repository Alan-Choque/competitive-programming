#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Fenwick {
    int n;
    vector<ll> bit;
    Fenwick(int n) : n(n), bit(n + 1, 0) {}
    void add(int idx, ll delta) {
        for (++idx; idx <= n; idx += idx & -idx) {
            bit[idx] += delta;
        }
    }
    ll sumPrefix(int idx) const {
        ll ans = 0;
        for (++idx; idx > 0; idx -= idx & -idx) {
            ans += bit[idx];
        }
        return ans;
    }
    ll rangeSum(int l, int r) const {
        if (l > r) return 0;
        ll ans = sumPrefix(r);
        if (l) ans -= sumPrefix(l - 1);
        return ans;
    }
};
struct HLD {
    int n;
    vector<vector<int>> g;
    vector<int> parent, depth, heavy, head, pos, sz;
    int timer = 0;
    HLD(int n) :
        n(n), g(n), parent(n, -1), depth(n),
        heavy(n, -1), head(n), pos(n), sz(n) {}
    void addEdge(int u, int v) {
        g[u].push_back(v);
        g[v].push_back(u);
    }
    int dfs(int u, int p) {
        parent[u] = p;
        sz[u] = 1;
        int bestSize = 0;
        for (int v : g[u]) {
            if (v == p) continue;
            depth[v] = depth[u] + 1;
            int sub = dfs(v, u);
            sz[u] += sub;
            if (sub > bestSize) {
                bestSize = sub;
                heavy[u] = v;
            }
        }
        return sz[u];
    }
    void decompose(int u, int h) {
        head[u] = h;
        pos[u] = timer++;
        if (heavy[u] != -1) {
            decompose(heavy[u], h);
        }
        for (int v : g[u]) {
            if (v == parent[u] || v == heavy[u]) continue;
            decompose(v, v);
        }
    }
    void build(int root = 0) {
        dfs(root, -1);
        decompose(root, root);
    }
    template<class Query>
    ll queryPath(int a, int b, Query rangeQuery) const {
        ll ans = 0;
        while (head[a] != head[b]) {
            if (depth[head[a]] < depth[head[b]]) {
                swap(a, b);
            }
            ans += rangeQuery(pos[head[a]], pos[a]);
            a = parent[head[a]];
        }
        if (depth[a] > depth[b]) swap(a, b);
        ans += rangeQuery(pos[a], pos[b]);
        return ans;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<ll> value(n);
    for (auto &x : value) cin >> x;
    HLD hld(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        hld.addEdge(u, v);
    }
    hld.build();
    Fenwick fw(n);
    for (int u = 0; u < n; ++u) {
        fw.add(hld.pos[u], value[u]);
    }
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int u;
            ll x;
            cin >> u >> x;
            --u;
            fw.add(hld.pos[u], x - value[u]);
            value[u] = x;
        } else {
            int u, v;
            cin >> u >> v;
            --u; --v;
            ll ans = hld.queryPath(
                u, v,
                [&](int l, int r) {
                    return fw.rangeSum(l, r);
                }
            );
            cout << ans << '\n';
        }
    }
    return 0;
}