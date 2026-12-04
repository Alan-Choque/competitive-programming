#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (1LL << 62);
struct Edge {
    int u, v;
    ll w;
};
struct BestTwo {
    ll d1 = INF, d2 = INF;
    int l1 = -1, l2 = -1;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<Edge> edges(m);
    vector<vector<pair<int,int>>> g(n);
    for (int i = 0; i < m; ++i) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        --u; --v;
        edges[i] = {u, v, w};
        g[u].push_back({v, i});
        g[v].push_back({u, i});
    }
    vector<ll> ans(m, INF);
    for (int s = 0; s < n; ++s) {
        vector<BestTwo> best(n);
        using State = tuple<ll,int,int>;
        priority_queue<State, vector<State>, greater<State>> pq;
        auto relax = [&](int v, int label, ll d) {
            auto &b = best[v];
            if (b.l1 == label) {
                if (d < b.d1) {
                    b.d1 = d;
                    pq.push({d, v, label});
                }
                return;
            }
            if (b.l2 == label) {
                if (d < b.d2) {
                    b.d2 = d;
                    if (b.d2 < b.d1) {
                        swap(b.d1, b.d2);
                        swap(b.l1, b.l2);
                    }
                    pq.push({d, v, label});
                }
                return;
            }
            if (d < b.d1) {
                b.d2 = b.d1;
                b.l2 = b.l1;
                b.d1 = d;
                b.l1 = label;
                pq.push({d, v, label});
            } else if (d < b.d2) {
                b.d2 = d;
                b.l2 = label;
                pq.push({d, v, label});
            }
        };
        for (auto [v, id] : g[s]) {
            relax(v, v, edges[id].w);
        }
        while (!pq.empty()) {
            auto [d, u, label] = pq.top();
            pq.pop();
            bool alive =
                (best[u].l1 == label && best[u].d1 == d) ||
                (best[u].l2 == label && best[u].d2 == d);
            if (!alive) continue;
            for (auto [v, id] : g[u]) {
                if (v == s) continue;
                relax(v, label, d + edges[id].w);
            }
        }
        for (auto [v, id] : g[s]) {
            ll cur = INF;
            if (best[v].l1 != v) cur = best[v].d1;
            else if (best[v].l2 != v) cur = best[v].d2;
            ans[id] = min(ans[id], cur);
        }
    }
    for (ll x : ans) {
        if (x == INF) cout << -1 << '\n';
        else cout << x << '\n';
    }
}