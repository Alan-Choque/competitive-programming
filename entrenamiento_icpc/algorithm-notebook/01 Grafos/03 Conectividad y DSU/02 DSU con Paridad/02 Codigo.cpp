#include <bits/stdc++.h>
using namespace std;
struct ParityDSU {
    vector<int> p, sz, xr;
    ParityDSU(int n) : p(n), sz(n, 1), xr(n, 0) {
        iota(p.begin(), p.end(), 0);
    }
    pair<int,int> find(int x) {
        if (p[x] == x) return {x, 0};
        auto [r, val] = find(p[x]);
        xr[x] ^= val;
        p[x] = r;
        return {p[x], xr[x]};
    }
    bool unite(int a, int b, int w) {
        auto [ra, xa] = find(a);
        auto [rb, xb] = find(b);
        if (ra == rb) {
            return ((xa ^ xb) == w);
        }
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
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    ParityDSU dsu(n);
    while (q--) {
        int a, b, w;
        cin >> a >> b >> w;
        --a; --b;
        if (!dsu.unite(a, b, w)) {
            cout << "CONTRADICTION\n";
        }
    }
    return 0;
}