#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
struct Circle {
    ll x, y, r;
};
bool touchOrOverlap(const Circle& a, const Circle& b) {
    ll dx = a.x - b.x;
    ll dy = a.y - b.y;
    ll rr = a.r + b.r;
    return (i128)dx * dx + (i128)dy * dy
        <= (i128)rr * rr;
}
struct DSU {
    vector<int> p, sz;
    DSU(int n) : p(n), sz(n, 1) {
        iota(p.begin(), p.end(), 0);
    }
    int find(int x) {
        return p[x] == x ? x : p[x] = find(p[x]);
    }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Circle> c(n);
    for (auto &x : c) cin >> x.x >> x.y >> x.r;
    DSU dsu(n);
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (touchOrOverlap(c[i], c[j])) {
                dsu.unite(i, j);
            }
        }
    }
    return 0;
}