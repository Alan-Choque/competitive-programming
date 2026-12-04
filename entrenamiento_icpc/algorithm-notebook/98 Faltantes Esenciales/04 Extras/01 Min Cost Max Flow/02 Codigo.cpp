#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (1LL << 60);
struct MinCostMaxFlow {
    struct Edge {
        int to, rev;
        ll cap, cost;
    };
    int n;
    vector<vector<Edge>> g;
    MinCostMaxFlow(int n) : n(n), g(n) {}
    void addEdge(int s, int t, ll cap, ll cost) {
        Edge a{t, (int)g[t].size(), cap, cost};
        Edge b{s, (int)g[s].size(), 0, -cost};
        g[s].push_back(a);
        g[t].push_back(b);
    }
    pair<ll,ll> minCostMaxFlow(int s, int t, ll maxFlow = INF) {
        ll flow = 0;
        ll cost = 0;
        vector<ll> potential(n, 0);
        // Potenciales iniciales robustos para costos negativos:
        // Bellman-Ford/SPFA desde s.
        {
            vector<ll> dist(n, INF);
            vector<bool> inq(n, false);
            queue<int> q;
            dist[s] = 0;
            q.push(s);
            inq[s] = true;
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                inq[u] = false;
                for (auto const& e : g[u]) {
                    if (e.cap == 0) continue;
                    if (dist[u] + e.cost < dist[e.to]) {
                        dist[e.to] = dist[u] + e.cost;
                        if (!inq[e.to]) {
                            inq[e.to] = true;
                            q.push(e.to);
                        }
                    }
                }
            }
            for (int i = 0; i < n; ++i) {
                if (dist[i] < INF) {
                    potential[i] = dist[i];
                }
            }
        }
        while (flow < maxFlow) {
            vector<ll> dist(n, INF);
            vector<int> pv(n, -1);
            vector<int> pe(n, -1);
            priority_queue<
                pair<ll,int>,
                vector<pair<ll,int>>,
                greater<pair<ll,int>>
            > pq;
            dist[s] = 0;
            pq.push({0, s});
            while (!pq.empty()) {
                auto [d, u] = pq.top();
                pq.pop();
                if (d != dist[u]) continue;
                for (int i = 0; i < (int)g[u].size(); ++i) {
                    auto const& e = g[u][i];
                    if (e.cap == 0) continue;
                    ll nd =
                        d
                        + e.cost
                        + potential[u]
                        - potential[e.to];
                    if (nd < dist[e.to]) {
                        dist[e.to] = nd;
                        pv[e.to] = u;
                        pe[e.to] = i;
                        pq.push({nd, e.to});
                    }
                }
            }
            if (dist[t] == INF) break;
            for (int v = 0; v < n; ++v) {
                if (dist[v] < INF) {
                    potential[v] += dist[v];
                }
            }
            ll add = maxFlow - flow;
            for (int v = t; v != s; v = pv[v]) {
                add = min(add, g[pv[v]][pe[v]].cap);
            }
            for (int v = t; v != s; v = pv[v]) {
                Edge &e = g[pv[v]][pe[v]];
                Edge &rev = g[v][e.rev];
                e.cap -= add;
                rev.cap += add;
                cost += add * e.cost;
            }
            flow += add;
        }
        return {flow, cost};
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, s, t;
    cin >> n >> m >> s >> t;
    --s; --t;
    MinCostMaxFlow mf(n);
    while (m--) {
        int u, v;
        ll cap, cost;
        cin >> u >> v >> cap >> cost;
        --u; --v;
        mf.addEdge(u, v, cap, cost);
    }
    auto [flow, cost] = mf.minCostMaxFlow(s, t);
    cout << flow << ' ' << cost << '\n';
    return 0;
}