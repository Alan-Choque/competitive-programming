#include <bits/stdc++.h>
using namespace std;
struct Node {
    array<int, 9> cnt{};
    int lazy = 0;
};
struct SegTree {
    int n;
    vector<Node> st;
    SegTree(int n) : n(n), st(4 * n) {
        build(1, 0, n - 1);
    }
    void build(int p, int l, int r) {
        st[p].cnt.fill(0);
        if (l == r) {
            st[p].cnt[1] = 1;
            return;
        }
        int m = (l + r) / 2;
        build(p * 2, l, m);
        build(p * 2 + 1, m + 1, r);
        pull(p);
    }
    void pull(int p) {
        for (int x = 0; x < 9; ++x) {
            st[p].cnt[x] =
                st[p * 2].cnt[x] +
                st[p * 2 + 1].cnt[x];
        }
    }
    void apply(int p, int shift) {
        shift %= 9;
        if (shift == 0) return;
        array<int, 9> nxt{};
        nxt.fill(0);
        for (int x = 0; x < 9; ++x) {
            nxt[(x + shift) % 9] = st[p].cnt[x];
        }
        st[p].cnt = nxt;
        st[p].lazy = (st[p].lazy + shift) % 9;
    }
    void push(int p) {
        if (st[p].lazy == 0) return;
        apply(p * 2, st[p].lazy);
        apply(p * 2 + 1, st[p].lazy);
        st[p].lazy = 0;
    }
    array<int, 9> query(int ql, int qr) {
        return query(1, 0, n - 1, ql, qr);
    }
    array<int, 9> query(
        int p, int l, int r,
        int ql, int qr
    ) {
        if (qr < l || r < ql) {
            array<int, 9> zero{};
            zero.fill(0);
            return zero;
        }
        if (ql <= l && r <= qr) {
            return st[p].cnt;
        }
        push(p);
        int m = (l + r) / 2;
        auto A = query(p * 2, l, m, ql, qr);
        auto B = query(p * 2 + 1, m + 1, r, ql, qr);
        for (int x = 0; x < 9; ++x) {
            A[x] += B[x];
        }
        return A;
    }
    void update(int ql, int qr, int shift) {
        update(1, 0, n - 1, ql, qr, shift);
    }
    void update(
        int p, int l, int r,
        int ql, int qr, int shift
    ) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            apply(p, shift);
            return;
        }
        push(p);
        int m = (l + r) / 2;
        update(p * 2, l, m, ql, qr, shift);
        update(p * 2 + 1, m + 1, r, ql, qr, shift);
        pull(p);
    }
    int pointQuery(int idx) {
        return pointQuery(1, 0, n - 1, idx);
    }
    int pointQuery(int p, int l, int r, int idx) {
        if (l == r) {
            for (int x = 0; x < 9; ++x) {
                if (st[p].cnt[x]) return x;
            }
            return -1;
        }
        push(p);
        int m = (l + r) / 2;
        if (idx <= m) {
            return pointQuery(p * 2, l, m, idx);
        }
        return pointQuery(p * 2 + 1, m + 1, r, idx);
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    cin >> N >> Q;
    SegTree seg(N);
    while (Q--) {
        int L, R;
        cin >> L >> R;
        auto cnt = seg.query(L, R);
        int bestNote = 0;
        for (int x = 1; x < 9; ++x) {
            if (cnt[x] >= cnt[bestNote]) {
                bestNote = x;
            }
        }
        seg.update(L, R, bestNote);
    }
    for (int i = 0; i < N; ++i) {
        cout << seg.pointQuery(i) << '\n';
    }
}