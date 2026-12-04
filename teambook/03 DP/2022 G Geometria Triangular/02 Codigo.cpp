#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (ll)4e18;
struct Point {
    int x, y;
    bool operator<(const Point& o) const {
        if (x != o.x) return x < o.x;
        return y < o.y;
    }
};
struct EdgeKey {
    Point a, b;
    bool operator<(const EdgeKey& o) const {
        if (a.x != o.a.x) return a.x < o.a.x;
        if (a.y != o.a.y) return a.y < o.a.y;
        if (b.x != o.b.x) return b.x < o.b.x;
        return b.y < o.b.y;
    }
};
EdgeKey makeKey(Point a, Point b) {
    if (b < a) swap(a, b);
    return {a, b};
}
ll area2(Point a, Point b, Point c) {
    ll x1 = (ll)b.x - a.x;
    ll y1 = (ll)b.y - a.y;
    ll x2 = (ll)c.x - a.x;
    ll y2 = (ll)c.y - a.y;
    return llabs(x1 * y2 - y1 * x2);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N; cin >> N;
    vector<ll> weight(N);
    vector<vector<int>> g(N);
    map<EdgeKey, int> owner;
    for (int i = 0; i < N; ++i) {
        Point p[3];
        for (int j = 0; j < 3; ++j) {
            cin >> p[j].x >> p[j].y;
        }
        weight[i] = area2(p[0], p[1], p[2]);
        for (int j = 0; j < 3; ++j) {
            EdgeKey key = makeKey(p[j], p[(j + 1) % 3]);
            auto it = owner.find(key);
            if (it == owner.end()) {
                owner[key] = i;
            } else {
                int other = it->second;
                g[i].push_back(other);
                g[other].push_back(i);
            }
        }
    }
    vector<int> parent(N, -1), order;
    order.reserve(N);
    parent[0] = 0;
    order.push_back(0);
    for (int qi = 0; qi < (int)order.size(); ++qi) {
        int u = order[qi];
        for (int v : g[u]) {
            if (parent[v] != -1) continue;
            parent[v] = u;
            order.push_back(v);
        }
    }
    vector<array<ll,2>> dp(N);
    for (int oi = N - 1; oi >= 0; --oi) {
        int u = order[oi];
        ll take = weight[u];
        ll skip = ((int)g[u].size() < 3 ? INF : 0);
        for (int v : g[u]) {
            if (parent[v] != u) continue;
            take += min(dp[v][0], dp[v][1]);
            if (skip < INF) {
                skip += dp[v][1];
                if (skip >= INF) skip = INF;
            }
        }
        dp[u][1] = min(take, INF);
        dp[u][0] = skip;
    }
    ll ans2 = min(dp[0][0], dp[0][1]);
    cout << ans2 / 2;
    if (ans2 & 1) cout << ".5\n";
    else cout << ".0\n";
}