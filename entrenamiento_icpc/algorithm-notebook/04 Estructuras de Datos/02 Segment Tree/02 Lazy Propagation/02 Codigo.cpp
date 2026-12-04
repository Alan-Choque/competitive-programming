#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct LazySegTree {
    int n;
    vector<ll> st, lazy;
    LazySegTree(int n) : n(n), st(4 * n, 0), lazy(4 * n, 0) {}
    void apply(int p, int l, int r, ll add) {
        st[p] += add * (r - l + 1);
        lazy[p] += add;
    }
    void push(int p, int l, int r) {
        if (lazy[p] == 0 || l == r) return;
        int m = (l + r) / 2;
        apply(p * 2, l, m, lazy[p]);
        apply(p * 2 + 1, m + 1, r, lazy[p]);
        lazy[p] = 0;
    }
    void update(int ql, int qr, ll add) {
        update(1, 0, n - 1, ql, qr, add);
    }
    void update(int p, int l, int r, int ql, int qr, ll add) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            apply(p, l, r, add);
            return;
        }
        push(p, l, r);
        int m = (l + r) / 2;
        update(p * 2, l, m, ql, qr, add);
        update(p * 2 + 1, m + 1, r, ql, qr, add);
        st[p] = st[p * 2] + st[p * 2 + 1];
    }
    ll query(int ql, int qr) {
        return query(1, 0, n - 1, ql, qr);
    }
    ll query(int p, int l, int r, int ql, int qr) {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) return st[p];
        push(p, l, r);
        int m = (l + r) / 2;
        return query(p * 2, l, m, ql, qr)
             + query(p * 2 + 1, m + 1, r, ql, qr);
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    LazySegTree seg(n);
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int l, r;
            ll x;
            cin >> l >> r >> x;
            --l; --r;
            seg.update(l, r, x);
        } else {
            int l, r;
            cin >> l >> r;
            --l; --r;
            cout << seg.query(l, r) << '\n';
        }
    }
    return 0;
}