#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
struct LevelDSU {
    vector<int> p;
    LevelDSU() = default;
    explicit LevelDSU(int n) : p(n, -1) {}
    int find(int x) {
        int r = x;
        while (p[r] >= 0) r = p[r];
        while (x != r) {
            int y = p[x];
            p[x] = r;
            x = y;
        }
        return r;
    }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (p[a] > p[b]) swap(a, b);
        p[a] += p[b];
        p[b] = a;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    string s;
    cin >> s;
    int LOG = 0;
    while ((1 << (LOG + 1)) <= N) ++LOG;
    vector<int> cnt(LOG + 1);
    vector<LevelDSU> dsu(LOG + 1);
    for (int k = 0; k <= LOG; ++k) {
        cnt[k] = N - (1 << k) + 1;
        dsu[k] = LevelDSU(2 * cnt[k]);
    }
    auto id = [&](int k, int copy, int start) {
        return copy * cnt[k] + start;
    };
    // The two representations of the same real variable.
    for (int i = 0; i < N; ++i) {
        dsu[0].unite(
            id(0, 0, i),
            id(0, 1, N - 1 - i)
        );
    }
    vector<int> lg(N + 1, 0);
    for (int i = 2; i <= N; ++i) {
        lg[i] = lg[i / 2] + 1;
    }
    for (int q = 0; q < M; ++q) {
        int l, r;
        cin >> l >> r;
        --l;
        --r;
        int len = r - l + 1;
        int k = lg[len];
        int B = 1 << k;
        int rl = N - 1 - r;
        int rr = N - 1 - l;
        dsu[k].unite(
            id(k, 0, l),
            id(k, 1, rl)
        );
        dsu[k].unite(
            id(k, 0, r - B + 1),
            id(k, 1, rr - B + 1)
        );
    }
    // Push equality information from larger blocks to their halves.
    for (int k = LOG; k >= 1; --k) {
        int C = cnt[k];
        int C2 = cnt[k - 1];
        int half = 1 << (k - 1);
        for (int node = 0; node < 2 * C; ++node) {
            int root = dsu[k].find(node);
            if (root == node) continue;
            int copyA = node / C;
            int startA = node % C;
            int copyB = root / C;
            int startB = root % C;
            dsu[k - 1].unite(
                copyA * C2 + startA,
                copyB * C2 + startB
            );
            dsu[k - 1].unite(
                copyA * C2 + startA + half,
                copyB * C2 + startB + half
            );
        }
    }
    vector<signed char> value(2 * N, -1);
    vector<unsigned char> seen(2 * N, 0);
    for (int i = 0; i < N; ++i) {
        if (s[i] == '?') continue;
        int r = dsu[0].find(i);
        int v = s[i] - '0';
        if (value[r] != -1 && value[r] != v) {
            cout << 0 << '\n';
            return 0;
        }
        value[r] = (signed char)v;
    }
    int freeComponents = 0;
    for (int i = 0; i < N; ++i) {
        int r = dsu[0].find(i);
        if (seen[r]) continue;
        seen[r] = 1;
        if (value[r] == -1) {
            ++freeComponents;
        }
    }
    ll ans = 1;
    ll base = 2;
    int e = freeComponents;
    while (e) {
        if (e & 1) ans = ans * base % MOD;
        base = base * base % MOD;
        e >>= 1;
    }
    cout << ans << '\n';
}