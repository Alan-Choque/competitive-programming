#include <bits/stdc++.h>
using namespace std;
struct DSU {
    vector<int> p, sz;
    DSU(int n): p(n), sz(n, 1) { iota(p.begin(), p.end(), 0); }
    int find(int x) { return p[x] == x ? x : p[x] = find(p[x]); }
    void unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
    }
};
struct Sensor {
    long long x, y, r;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long M, N;
    int K;
    cin >> M >> N >> K;
    vector<Sensor> a(K);
    for (auto &s : a) cin >> s.x >> s.y >> s.r;
    DSU dsu(K);
    for (int i = 0; i < K; ++i) {
        for (int j = i + 1; j < K; ++j) {
            long long dx = a[i].x - a[j].x;
            long long dy = a[i].y - a[j].y;
            long long rr = a[i].r + a[j].r;
            if (dx * dx + dy * dy <= rr * rr)
                dsu.unite(i, j);
        }
    }
    vector<array<bool,4>> touch(K);
    for (int i = 0; i < K; ++i) {
        int r = dsu.find(i);
        touch[r][0] = touch[r][0] || (a[i].x - a[i].r <= 0); // izquierda
        touch[r][1] = touch[r][1] || (a[i].x + a[i].r >= M); // derecha
        touch[r][2] = touch[r][2] || (a[i].y - a[i].r <= 0); // abajo
        touch[r][3] = touch[r][3] || (a[i].y + a[i].r >= N); // arriba
    }
    for (int i = 0; i < K; ++i) {
        if (dsu.find(i) != i) continue;
        auto t = touch[i];
        if ((t[0] && t[1]) ||
            (t[2] && t[3]) ||
            (t[0] && t[2]) ||
            (t[1] && t[3])) {
            cout << "N\n";
            return 0;
        }
    }
    cout << "S\n";
}