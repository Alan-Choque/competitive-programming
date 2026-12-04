#include <bits/stdc++.h>
using namespace std;
struct DSU {
    vector<int> p, sz, xr;
    DSU(int n) : p(n), sz(n, 1), xr(n, 0) {
        iota(p.begin(), p.end(), 0);
    }
    pair<int,int> find(int x) {
        if (p[x] == x) return {x, 0};
        auto [r, v] = find(p[x]);
        xr[x] ^= v;
        p[x] = r;
        return {p[x], xr[x]};
    }
    bool unite(int a, int b, int w) {
        auto [ra, xa] = find(a);
        auto [rb, xb] = find(b);
        if (ra == rb) return ((xa ^ xb) == w);
        if (sz[ra] < sz[rb]) {
            swap(ra, rb);
            swap(xa, xb);
        }
        p[rb] = ra;
        xr[rb] = xa ^ xb ^ w;
        sz[ra] += sz[rb];
        return true;
    }
};
struct Edge {
    int u, v;
    long long w;
};
static uint64_t key_pair(int a, int b) {
    if (a > b) swap(a, b);
    return (uint64_t)(uint32_t)a << 32 | (uint32_t)b;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    vector<Edge> e(M);
    for (auto &x : e) {
        cin >> x.u >> x.v >> x.w;
        --x.u;
        --x.v;
    }
    sort(e.begin(), e.end(), [](const Edge& a, const Edge& b) {
        return a.w > b.w;
    });
    DSU dsu(N);
    vector<int> freq(2 * N, 0), touched;
    vector<long long> ans;
    bool bip = true;
    for (int l = 0; l < M && bip; ) {
        int r = l;
        while (r < M && e[r].w == e[l].w) ++r;
        vector<pair<int,int>> sets;
        sets.reserve(r - l);
        unordered_map<uint64_t, int> pairFreq;
        pairFreq.reserve((r - l) * 2 + 1);
        touched.clear();
        auto add_freq = [&](int x) {
            if (freq[x] == 0) touched.push_back(x);
            ++freq[x];
        };
        for (int i = l; i < r; ++i) {
            auto [ru, pu] = dsu.find(e[i].u);
            auto [rv, pv] = dsu.find(e[i].v);
            if (ru == rv) {
                if (pu != pv) continue;
                int a = 2 * ru + pu;
                sets.push_back({a, -1});
                add_freq(a);
            } else {
                int a = 2 * ru + pu;
                int b = 2 * rv + pv;
                if (a > b) swap(a, b);
                sets.push_back({a, b});
                add_freq(a);
                add_freq(b);
                ++pairFreq[key_pair(a, b)];
            }
        }
        int K = (int)sets.size();
        bool possible = false;
        if (K >= 2) {
            for (auto [a, b] : sets) {
                if (b == -1) {
                    if (K - freq[a] > 0) {
                        possible = true;
                        break;
                    }
                } else {
                    int both = pairFreq[key_pair(a, b)];
                    if (K - freq[a] - freq[b] + both > 0) {
                        possible = true;
                        break;
                    }
                }
            }
        }
        if (possible) ans.push_back(e[l].w);
        for (int x : touched) freq[x] = 0;
        for (int i = l; i < r; ++i) {
            if (!dsu.unite(e[i].u, e[i].v, 1)) {
                bip = false;
                break;
            }
        }
        l = r;
    }
    if (bip) ans.push_back(0);
    if (ans.empty()) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    sort(ans.begin(), ans.end());
    ans.erase(unique(ans.begin(), ans.end()), ans.end());
    for (long long x : ans) cout << x << '\n';
}