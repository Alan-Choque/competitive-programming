#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
const long long MOD = 1000000007LL;
struct Key {
    ull a, b;
    bool operator==(const Key& o) const {
        return a == o.a && b == o.b;
    }
};
struct HashKey {
    size_t operator()(const Key& k) const {
        ull x = k.a + 0x9e3779b97f4a7c15ULL;
        x ^= k.b + 0x9e3779b97f4a7c15ULL + (x << 6) + (x >> 2);
        return (size_t)x;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    array<ull,2> mask = {0, 0};
    for (int i = 0; i < N; ++i) {
        mask[i >> 6] |= 1ULL << (i & 63);
    }
    vector<array<ull,2>> adj(N, {0, 0});
    for (int i = 0; i < M; ++i) {
        int u, v;
        cin >> u >> v;
        --u;
        --v;
        adj[u][v >> 6] |= 1ULL << (v & 63);
        adj[v][u >> 6] |= 1ULL << (u & 63);
    }
    if (N == 1) {
        cout << 2 << '\n';
        return 0;
    }
    auto bit = [&](const array<ull,2>& x, int p) -> int {
        return (x[p >> 6] >> (p & 63)) & 1ULL;
    };
    auto final_neighbors = [&](int u, const array<ull,2>& x) {
        array<ull,2> diff;
        if (!bit(x, u)) {
            diff = x;
        } else {
            diff = {mask[0] ^ x[0], mask[1] ^ x[1]};
        }
        return array<ull,2>{
            adj[u][0] ^ diff[0],
            adj[u][1] ^ diff[1]
        };
    };
    auto is_tree = [&](const array<ull,2>& x) -> bool {
        long long twiceEdges = 0;
        for (int u = 0; u < N; ++u) {
            auto nb = final_neighbors(u, x);
            twiceEdges += __builtin_popcountll(nb[0]);
            twiceEdges += __builtin_popcountll(nb[1]);
        }
        if (twiceEdges != 2LL * (N - 1)) return false;
        array<ull,2> vis = {1ULL, 0ULL};
        array<ull,2> frontier = vis;
        while (frontier[0] || frontier[1]) {
            array<ull,2> nxt = {0, 0};
            for (int block = 0; block < 2; ++block) {
                ull z = frontier[block];
                while (z) {
                    int b = __builtin_ctzll(z);
                    int u = block * 64 + b;
                    z &= z - 1;
                    if (u >= N) continue;
                    auto nb = final_neighbors(u, x);
                    nxt[0] |= nb[0];
                    nxt[1] |= nb[1];
                }
            }
            nxt[0] &= ~vis[0];
            nxt[1] &= ~vis[1];
            nxt[0] &= mask[0];
            nxt[1] &= mask[1];
            vis[0] |= nxt[0];
            vis[1] |= nxt[1];
            frontier = nxt;
        }
        int cnt = __builtin_popcountll(vis[0]) +
                  __builtin_popcountll(vis[1]);
        return cnt == N;
    };
    unordered_set<Key, HashKey> good;
    good.reserve(N * N * 2);
    for (int leaf = 0; leaf < N; ++leaf) {
        for (int parent = 0; parent < N; ++parent) {
            if (leaf == parent) continue;
            array<ull,2> x = {0, 0};
            for (int u = 0; u < N; ++u) {
                if (u == leaf) continue;
                int val;
                int a = (adj[leaf][u >> 6] >> (u & 63)) & 1ULL;
                if (u == parent) val = a ^ 1;
                else val = a;
                if (val) x[u >> 6] |= 1ULL << (u & 63);
            }
            if (bit(x, 0)) {
                x[0] ^= mask[0];
                x[1] ^= mask[1];
            }
            if (is_tree(x)) {
                good.insert({x[0], x[1]});
            }
        }
    }
    long long ans = (2LL * (long long)good.size()) % MOD;
    cout << ans << '\n';
}