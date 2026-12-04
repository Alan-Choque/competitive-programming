#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll NEG_INF = -(1LL << 60);
const int INF_NAME = 1e9;
struct Info {
    ll mx;
    int name;
};
Info mergeInfo(const Info& a, const Info& b) {
    if (a.mx > b.mx) return a;
    if (b.mx > a.mx) return b;
    return {a.mx, min(a.name, b.name)};
}
struct SegTree {
    int n;
    vector<ll> mx, lazy;
    vector<int> minName;
    SegTree() = default;
    SegTree(
        const vector<ll>& initialDiff,
        const vector<int>& initialName
    ) {
        n = (int)initialDiff.size();
        mx.assign(4 * n, NEG_INF);
        lazy.assign(4 * n, 0);
        minName.assign(4 * n, INF_NAME);
        build(1, 0, n - 1, initialDiff, initialName);
    }
    void build(
        int p, int l, int r,
        const vector<ll>& diff,
        const vector<int>& name
    ) {
        if (l == r) {
            mx[p] = diff[l];
            minName[p] = name[l];
            return;
        }
        int m = (l + r) / 2;
        build(p * 2, l, m, diff, name);
        build(p * 2 + 1, m + 1, r, diff, name);
        pull(p);
    }
    void pull(int p) {
        if (mx[p * 2] > mx[p * 2 + 1]) {
            mx[p] = mx[p * 2];
            minName[p] = minName[p * 2];
        } else if (mx[p * 2 + 1] > mx[p * 2]) {
            mx[p] = mx[p * 2 + 1];
            minName[p] = minName[p * 2 + 1];
        } else {
            mx[p] = mx[p * 2];
            minName[p] = min(minName[p * 2], minName[p * 2 + 1]);
        }
    }
    void apply(int p, ll add) {
        if (mx[p] != NEG_INF) {
            mx[p] += add;
        }
        lazy[p] += add;
    }
    void push(int p) {
        if (lazy[p] == 0) return;
        apply(p * 2, lazy[p]);
        apply(p * 2 + 1, lazy[p]);
        lazy[p] = 0;
    }
    void rangeAdd(int ql, int qr, ll add) {
        if (ql > qr) return;
        rangeAdd(1, 0, n - 1, ql, qr, add);
    }
    void rangeAdd(
        int p, int l, int r,
        int ql, int qr, ll add
    ) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            apply(p, add);
            return;
        }
        push(p);
        int m = (l + r) / 2;
        rangeAdd(p * 2, l, m, ql, qr, add);
        rangeAdd(p * 2 + 1, m + 1, r, ql, qr, add);
        pull(p);
    }
    void setName(int idx, int value) {
        setName(1, 0, n - 1, idx, value);
    }
    void setName(int p, int l, int r, int idx, int value) {
        if (l == r) {
            minName[p] = value;
            return;
        }
        push(p);
        int m = (l + r) / 2;
        if (idx <= m) {
            setName(p * 2, l, m, idx, value);
        } else {
            setName(p * 2 + 1, m + 1, r, idx, value);
        }
        pull(p);
    }
    Info query(int ql, int qr) {
        if (ql > qr) return {NEG_INF, INF_NAME};
        return query(1, 0, n - 1, ql, qr);
    }
    Info query(
        int p, int l, int r,
        int ql, int qr
    ) {
        if (qr < l || r < ql) {
            return {NEG_INF, INF_NAME};
        }
        if (ql <= l && r <= qr) {
            return {mx[p], minName[p]};
        }
        push(p);
        int m = (l + r) / 2;
        return mergeInfo(
            query(p * 2, l, m, ql, qr),
            query(p * 2 + 1, m + 1, r, ql, qr)
        );
    }
    int firstPositive(int ql, int qr) {
        if (ql > qr) return -1;
        return firstPositive(1, 0, n - 1, ql, qr);
    }
    int firstPositive(
        int p, int l, int r,
        int ql, int qr
    ) {
        if (qr < l || r < ql || mx[p] <= 0) {
            return -1;
        }
        if (l == r) return l;
        push(p);
        int m = (l + r) / 2;
        int left = firstPositive(
            p * 2, l, m, ql, qr
        );
        if (left != -1) return left;
        return firstPositive(
            p * 2 + 1, m + 1, r, ql, qr
        );
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N; cin >> N;
    int V = 2 * N - 1;
    vector<ll> volume(V, 0);
    vector<int> winner(V, -1);
    for (int i = 0; i < N; ++i) {
        cin >> volume[i];
        winner[i] = i;
    }
    vector<array<int, 2>> child(V, array<int,2>{-1, -1});
    vector<int> parent(V, -1);
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        cin >> a >> b;
        --a; --b;
        int v = N + i;
        child[v] = {a, b};
        parent[a] = v;
        parent[b] = v;
        volume[v] = volume[a] + volume[b];
        if (volume[a] > volume[b]) {
            winner[v] = winner[a];
        } else if (volume[b] > volume[a]) {
            winner[v] = winner[b];
        } else {
            winner[v] = min(winner[a], winner[b]);
        }
    }
    int root = V - 1;
    if (N == 1) {
        cout << 1 << '\n';
        int Q;
        cin >> Q;
        while (Q--) {
            int n;
            ll q;
            cin >> n >> q;
            cout << 1 << '\n';
        }
        return 0;
    }
    vector<int> subSize(V, 1);
    vector<int> heavy(V, -1), light(V, -1);
    for (int v = N; v < V; ++v) {
        int a = child[v][0];
        int b = child[v][1];
        subSize[v] = 1 + subSize[a] + subSize[b];
        if (subSize[a] >= subSize[b]) {
            heavy[v] = a;
            light[v] = b;
        } else {
            heavy[v] = b;
            light[v] = a;
        }
    }
    vector<int> head(V, -1), pos(V, -1);
    vector<int> chainTail(V, -1);
    int timer = 0;
    vector<pair<int,int>> starts;
    starts.push_back({root, root});
    while (!starts.empty()) {
        auto [start, h] = starts.back();
        starts.pop_back();
        int cur = start;
        int last = cur;
        while (true) {
            head[cur] = h;
            pos[cur] = timer++;
            last = cur;
            if (cur < N) break;
            starts.push_back({light[cur], light[cur]});
            cur = heavy[cur];
        }
        chainTail[h] = last;
    }
    vector<ll> initialDiff(V, NEG_INF);
    vector<int> initialName(V, INF_NAME);
    for (int v = N; v < V; ++v) {
        int h = heavy[v];
        int l = light[v];
        initialDiff[pos[v]] = volume[l] - volume[h];
        initialName[pos[v]] = winner[l];
    }
    SegTree seg(initialDiff, initialName);
    auto chainWinner = [&](int h) -> int {
        int L = pos[h];
        int tail = chainTail[h];
        int R = pos[tail] - 1;
        if (L > R) {
            return tail;
        }
        int g = seg.firstPositive(L, R);
        int baseWinner;
        int prefixR;
        if (g == -1) {
            baseWinner = tail;
            prefixR = R;
        } else {
            Info atG = seg.query(g, g);
            baseWinner = atG.name;
            prefixR = g - 1;
        }
        if (L <= prefixR) {
            Info pref = seg.query(L, prefixR);
            if (pref.mx == 0) {
                baseWinner = min(baseWinner, pref.name);
            }
        }
        return baseWinner;
    };
    cout << winner[root] + 1 << '\n';
    int Q;
    cin >> Q;
    while (Q--) {
        int source;
        ll delta;
        cin >> source >> delta;
        --source;
        int h = head[source];
        // Inside the source's chain the update always goes through
        // heavy-child edges.
        seg.rangeAdd(
            pos[h],
            pos[source] - 1,
            -delta
        );
        int w = chainWinner(h);
        while (h != root) {
            int p = parent[h];
            int ph = head[p];
            // At p the updated subtree is the light child.
            // Above p, inside the same heavy chain, it belongs to the
            // heavy child.
            seg.rangeAdd(
                pos[ph],
                pos[p] - 1,
                -delta
            );
            seg.rangeAdd(
                pos[p],
                pos[p],
                +delta
            );
            seg.setName(pos[p], w);
            w = chainWinner(ph);
            h = ph;
        }
        cout << w + 1 << '\n';
    }
}