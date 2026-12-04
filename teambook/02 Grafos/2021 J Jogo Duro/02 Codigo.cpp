#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (1LL << 60);
struct Dinic {
    struct Edge {
        int to, rev;
        ll cap;
    };
    int n;
    vector<vector<Edge>> g;
    vector<int> level, it;
    Dinic(int n) : n(n), g(n), level(n), it(n) {}
    void addEdge(int s, int t, ll cap) {
        Edge a{t, (int)g[t].size(), cap};
        Edge b{s, (int)g[s].size(), 0};
        g[s].push_back(a);
        g[t].push_back(b);
    }
    void addUndirected(int a, int b, ll cap) {
        addEdge(a, b, cap);
        addEdge(b, a, cap);
    }
    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        queue<int> q;
        level[s] = 0;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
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
            if (e.cap <= 0 || level[e.to] != level[u] + 1)
                continue;
            ll got = dfs(e.to, t, min(f, e.cap));
            if (!got) continue;
            e.cap -= got;
            g[e.to][e.rev].cap += got;
            return got;
        }
        return 0;
    }
    ll maxflow(int s, int t) {
        ll ans = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (ll f = dfs(s, t, INF)) {
                ans += f;
            }
        }
        return ans;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, K;
    ll C;
    cin >> N >> M >> K >> C;
    vector<vector<ll>> P(N, vector<ll>(M));
    vector<ll> best(N, 0);
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < M; ++j) {
            cin >> P[i][j];
            best[i] = max(best[i], P[i][j]);
        }
    }
    vector<pair<int,int>> friends(K);
    for (auto &[u, v] : friends) {
        cin >> u >> v;
        --u;
        --v;
    }
    if (M == 1) {
        ll ans = 0;
        for (int i = 0; i < N; ++i) ans += P[i][0];
        cout << ans << '\n';
        return 0;
    }
    int V = N * (M - 1);
    int S = V;
    int T = V + 1;
    Dinic din(V + 2);
    auto id = [&](int player, int t) {
        return player * (M - 1) + t;
    };
    ll constantCost = 0;
    ll sumBest = 0;
    for (int i = 0; i < N; ++i) {
        sumBest += best[i];
        vector<ll> D(M);
        for (int j = 0; j < M; ++j) {
            D[j] = best[i] - P[i][j];
        }
        constantCost += D[0];
        for (int t = 0; t < M - 1; ++t) {
            ll delta = D[t + 1] - D[t];
            int v = id(i, t);
            if (delta >= 0) {
                din.addEdge(v, T, delta);
            } else {
                din.addEdge(S, v, -delta);
                constantCost += delta;
            }
        }
        for (int t = 0; t + 1 < M - 1; ++t) {
            din.addEdge(id(i, t + 1), id(i, t), INF);
        }
    }
    for (auto [u, v] : friends) {
        for (int t = 0; t < M - 1; ++t) {
            din.addUndirected(id(u, t), id(v, t), C);
        }
    }
    ll cut = din.maxflow(S, T);
    ll minCost = constantCost + cut;
    ll answer = sumBest - minCost;
    cout << answer << '\n';
}