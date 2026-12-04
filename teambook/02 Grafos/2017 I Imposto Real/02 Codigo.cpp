#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Edge {
    int to;
    ll w;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll cap;
    cin >> n >> cap;
    vector<ll> gold(n);
    for (ll &x : gold) cin >> x;
    vector<vector<Edge>> g(n);
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        --u; --v;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    ll ans = 0;
    function<ll(int,int)> dfs = [&](int u, int p) -> ll {
        ll sum = gold[u];
        for (auto [v, w] : g[u]) {
            if (v == p) continue;
            ll sub = dfs(v, u);
            ll trips = (sub + cap - 1) / cap;
            ans += 2LL * w * trips;
            sum += sub;
        }
        return sum;
    };
    dfs(0, -1);
    cout << ans << '\n';
}