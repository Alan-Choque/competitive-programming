#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (1LL << 60);
struct Query {
    int a, b, k, id;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, r;
    cin >> n >> r;
    vector<ll> temp(n);
    for (ll &x : temp) cin >> x;
    vector<vector<ll>> base(n, vector<ll>(n, INF));
    for (int i = 0; i < n; ++i) base[i][i] = 0;
    for (int i = 0; i < r; ++i) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        --u; --v;
        base[u][v] = base[v][u] = min(base[u][v], w);
    }
    int q;
    cin >> q;
    vector<Query> cold, hot;
    vector<ll> ans(q, -1);
    for (int id = 0; id < q; ++id) {
        int a, b, k, t;
        cin >> a >> b >> k >> t;
        --a; --b;
        if (t == 0) cold.push_back({a, b, k, id});
        else hot.push_back({a, b, k, id});
    }
    auto solve = [&](vector<Query> qs, bool descending) {
        sort(qs.begin(), qs.end(), [](const Query &x, const Query &y) {
            return x.k < y.k;
        });
        vector<int> ord(n);
        iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int a, int b) {
            if (temp[a] != temp[b])
                return descending ? temp[a] > temp[b] : temp[a] < temp[b];
            return a < b;
        });
        vector<vector<int>> groups;
        for (int v : ord) {
            if (groups.empty() || temp[groups.back()[0]] != temp[v])
                groups.push_back({});
            groups.back().push_back(v);
        }
        vector<vector<ll>> d = base;
        int usedGroups = 0;
        for (const Query &qu : qs) {
            int need = min<int>(qu.k, groups.size());
            while (usedGroups < need) {
                for (int k : groups[usedGroups]) {
                    for (int i = 0; i < n; ++i) {
                        if (d[i][k] == INF) continue;
                        for (int j = 0; j < n; ++j) {
                            if (d[k][j] == INF) continue;
                            ll nd = d[i][k] + d[k][j];
                            if (nd < d[i][j]) d[i][j] = nd;
                        }
                    }
                }
                ++usedGroups;
            }
            ans[qu.id] = (d[qu.a][qu.b] == INF ? -1 : d[qu.a][qu.b]);
        }
    };
    solve(cold, false);
    solve(hot, true);
    for (ll x : ans) cout << x << '\n';
}