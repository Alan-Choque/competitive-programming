#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Dinic {
    struct Edge {
        int to, rev;
        ll cap;
    };
    int n;
    vector<vector<Edge>> g;
    vector<int> level, it;
    Dinic(int n) : n(n), g(n), level(n), it(n) {}
    void addEdge(int u, int v, ll cap) {
        Edge a{v, (int)g[v].size(), cap};
        Edge b{u, (int)g[u].size(), 0};
        g[u].push_back(a);
        g[v].push_back(b);
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto &e : g[u]) {
                if (e.cap > 0 && level[e.to] == -1) {
                    level[e.to] = level[u] + 1;
                    q.push(e.to);
                }
            }
        }
        return level[t] != -1;
    }
    ll dfs(int u, int t, ll f) {
        if (u == t) return f;
        for (int &i = it[u]; i < (int)g[u].size(); ++i) {
            Edge &e = g[u][i];
            if (e.cap <= 0 || level[e.to] != level[u] + 1) continue;
            ll got = dfs(e.to, t, min(f, e.cap));
            if (!got) continue;
            e.cap -= got;
            g[e.to][e.rev].cap += got;
            return got;
        }
        return 0;
    }
    ll maxflow(int s, int t) {
        ll flow = 0;
        const ll INF = (1LL << 60);
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (ll f = dfs(s, t, INF)) flow += f;
        }
        return flow;
    }
};
struct Route {
    int station, refinery, time;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int P, R, C;
    cin >> P >> R >> C;
    vector<ll> demand(P), stock(R);
    ll need = 0;
    for (auto &x : demand) {
        cin >> x;
        need += x;
    }
    for (auto &x : stock) cin >> x;
    vector<Route> routes(C);
    vector<int> times;
    times.reserve(C);
    for (auto &e : routes) {
        cin >> e.station >> e.refinery >> e.time;
        --e.station;
        --e.refinery;
        times.push_back(e.time);
    }
    sort(times.begin(), times.end());
    times.erase(unique(times.begin(), times.end()), times.end());
    auto can = [&](int limit) {
        int S = P + R;
        int T = S + 1;
        Dinic din(T + 1);
        for (int j = 0; j < R; ++j)
            din.addEdge(S, P + j, stock[j]);
        for (int i = 0; i < P; ++i)
            din.addEdge(i, T, demand[i]);
        for (auto &e : routes) {
            if (e.time <= limit)
                din.addEdge(P + e.refinery, e.station, need);
        }
        return din.maxflow(S, T) == need;
    };
    if (times.empty() || !can(times.back())) {
        cout << -1 << '\n';
        return 0;
    }
    int lo = 0, hi = (int)times.size() - 1;
    while (lo < hi) {
        int mid = (lo + hi) / 2;
        if (can(times[mid])) hi = mid;
        else lo = mid + 1;
    }
    cout << times[lo] << '\n';
}