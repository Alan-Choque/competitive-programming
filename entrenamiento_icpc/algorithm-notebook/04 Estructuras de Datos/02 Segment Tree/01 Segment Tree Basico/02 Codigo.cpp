#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct SegmentTree {
    int n;
    vector<ll> st;
    SegmentTree(const vector<ll>& a) {
        n = (int)a.size();
        st.assign(4 * n, 0);
        build(1, 0, n - 1, a);
    }
    void build(int p, int l, int r, const vector<ll>& a) {
        if (l == r) {
            st[p] = a[l];
            return;
        }
        int m = (l + r) / 2;
        build(p * 2, l, m, a);
        build(p * 2 + 1, m + 1, r, a);
        st[p] = st[p * 2] + st[p * 2 + 1];
    }
    void update(int idx, ll value) {
        update(1, 0, n - 1, idx, value);
    }
    void update(int p, int l, int r, int idx, ll value) {
        if (l == r) {
            st[p] = value;
            return;
        }
        int m = (l + r) / 2;
        if (idx <= m) {
            update(p * 2, l, m, idx, value);
        } else {
            update(p * 2 + 1, m + 1, r, idx, value);
        }
        st[p] = st[p * 2] + st[p * 2 + 1];
    }
    ll query(int ql, int qr) const {
        return query(1, 0, n - 1, ql, qr);
    }
    ll query(int p, int l, int r, int ql, int qr) const {
        if (qr < l || r < ql) return 0;
        if (ql <= l && r <= qr) {
            return st[p];
        }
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
    vector<ll> a(n);
    for (auto &x : a) cin >> x;
    SegmentTree seg(a);
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int idx;
            ll value;
            cin >> idx >> value;
            --idx;
            seg.update(idx, value);
        } else {
            int l, r;
            cin >> l >> r;
            --l; --r;
            cout << seg.query(l, r) << '\n';
        }
    }
    return 0;
}