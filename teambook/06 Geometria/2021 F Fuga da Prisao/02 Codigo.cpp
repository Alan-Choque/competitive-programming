#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
struct Point {
    ll x, y;
};
struct Edge {
    ll xl, yl;
    ll xr, yr;
    int poly;
    // Direction of the original CCW polygon edge.
    ll originalDx;
};
vector<Edge> edges;
ll sweepX;
struct QueryY {
    ll y;
};
i128 yNumerator(const Edge& e) {
    ll dx = e.xr - e.xl;
    ll dy = e.yr - e.yl;
    return
        (i128)e.yl * dx +
        (i128)dy * (sweepX - e.xl);
}
i128 yDenominator(const Edge& e) {
    return (i128)(e.xr - e.xl);
}
int compareEdges(int a, int b) {
    if (a == b) return 0;
    const Edge& A = edges[a];
    const Edge& B = edges[b];
    i128 na = yNumerator(A);
    i128 da = yDenominator(A);
    i128 nb = yNumerator(B);
    i128 db = yDenominator(B);
    i128 L = na * db;
    i128 R = nb * da;
    if (L < R) return -1;
    if (L > R) return 1;
    // At an event coordinate two incident edges of the same polygon
    // may meet. Order them as they appear immediately to the right.
    i128 slopeL =
        (i128)(A.yr - A.yl) *
        (B.xr - B.xl);
    i128 slopeR =
        (i128)(B.yr - B.yl) *
        (A.xr - A.xl);
    if (slopeL < slopeR) return -1;
    if (slopeL > slopeR) return 1;
    return a < b ? -1 : 1;
}
struct EdgeComparator {
    using is_transparent = void;
    bool operator()(int a, int b) const {
        return compareEdges(a, b) < 0;
    }
    bool operator()(int a, const QueryY& q) const {
        const Edge& A = edges[a];
        i128 n = yNumerator(A);
        i128 d = yDenominator(A);
        return n < (i128)q.y * d;
    }
    bool operator()(const QueryY& q, int a) const {
        const Edge& A = edges[a];
        i128 n = yNumerator(A);
        i128 d = yDenominator(A);
        return (i128)q.y * d < n;
    }
};
struct Event {
    ll x;
    int type;
    int id;
};
// type:
// 0 = parent query for polygon
// 1 = edge ends
// 2 = edge starts
vector<int> treeDistances(
    const vector<vector<int>>& g,
    int source
) {
    int n = (int)g.size();
    vector<int> dist(n, -1);
    queue<int> q;
    dist[source] = 0;
    q.push(source);
    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v : g[u]) {
            if (dist[v] != -1) continue;
            dist[v] = dist[u] + 1;
            q.push(v);
        }
    }
    return dist;
}
int farthest(const vector<int>& dist) {
    return max_element(
        dist.begin(),
        dist.end()
    ) - dist.begin();
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N; cin >> N;
    vector<Event> events;
    events.reserve(1400000);
    vector<ll> queryY(N);
    edges.reserve(600000);
    for (int poly = 0; poly < N; ++poly) {
        int K;
        cin >> K;
        vector<Point> p(K);
        for (Point& q : p) {
            cin >> q.x >> q.y;
        }
        int left = 0;
        for (int i = 1; i < K; ++i) {
            if (
                p[i].x < p[left].x ||
                (
                    p[i].x == p[left].x &&
                    p[i].y < p[left].y
                )
            ) {
                left = i;
            }
        }
        queryY[poly] = p[left].y;
        events.push_back({
            p[left].x,
            0,
            poly
        });
        for (int i = 0; i < K; ++i) {
            Point a = p[i];
            Point b = p[(i + 1) % K];
            ll originalDx = b.x - a.x;
            if (originalDx == 0) {
                continue;
            }
            Edge e;
            e.poly = poly;
            e.originalDx = originalDx;
            if (a.x < b.x) {
                e.xl = a.x;
                e.yl = a.y;
                e.xr = b.x;
                e.yr = b.y;
            } else {
                e.xl = b.x;
                e.yl = b.y;
                e.xr = a.x;
                e.yr = a.y;
            }
            int eid = (int)edges.size();
            edges.push_back(e);
            events.push_back({
                e.xl,
                2,
                eid
            });
            events.push_back({
                e.xr,
                1,
                eid
            });
        }
    }
    sort(events.begin(), events.end(), [](const Event& a, const Event& b) {
        if (a.x != b.x) return a.x < b.x;
        return a.type < b.type;
    });
    int OUTSIDE = N;
    vector<int> parent(N, OUTSIDE);
    set<int, EdgeComparator> active;
    using It = set<int, EdgeComparator>::iterator;
    vector<It> where(edges.size());
    for (int l = 0; l < (int)events.size(); ) {
        int r = l;
        ll x = events[l].x;
        while (
            r < (int)events.size() &&
            events[r].x == x
        ) {
            ++r;
        }
        // The set represents the order immediately before x.
        // Evaluating old edges at x is enough for comparison against
        // query vertices because no wall from another polygon passes
        // through a query vertex.
        sweepX = x;
        // 1) Parent queries before inserting the new polygon.
        for (int i = l; i < r; ++i) {
            if (events[i].type != 0) continue;
            int poly = events[i].id;
            ll y = queryY[poly];
            auto it = active.lower_bound(QueryY{y});
            if (it == active.begin()) {
                parent[poly] = OUTSIDE;
                continue;
            }
            --it;
            const Edge& e = edges[*it];
            int q = e.poly;
            // Polygon vertices are CCW, so the interior is to the left
            // of the directed edge.
            //
            // dx > 0: interior is above the edge.
            // dx < 0: interior is below the edge.
            if (e.originalDx > 0) {
                parent[poly] = q;
            } else {
                parent[poly] = parent[q];
            }
        }
        // 2) Remove edges that cease to be active at x.
        for (int i = l; i < r; ++i) {
            if (events[i].type != 1) continue;
            int eid = events[i].id;
            active.erase(where[eid]);
        }
        // 3) Insert edges that become active just after x.
        for (int i = l; i < r; ++i) {
            if (events[i].type != 2) continue;
            int eid = events[i].id;
            where[eid] = active.insert(eid).first;
        }
        l = r;
    }
    vector<vector<int>> tree(N + 1);
    for (int v = 0; v < N; ++v) {
        tree[v].push_back(parent[v]);
        tree[parent[v]].push_back(v);
    }
    vector<int> depth =
        treeDistances(tree, OUTSIDE);
    int A =
        farthest(depth);
    vector<int> distA =
        treeDistances(tree, A);
    int B =
        farthest(distA);
    vector<int> distB =
        treeDistances(tree, B);
    int answer = 0;
    for (int v = 0; v <= N; ++v) {
        int eccentricity =
            max(distA[v], distB[v]);
        answer = max(
            answer,
            depth[v] + eccentricity
        );
    }
    cout << answer << '\n';
}