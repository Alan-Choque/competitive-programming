#include <bits/stdc++.h>
using namespace std;
struct SparseTable {
    int n, LOG;
    vector<int> lg;
    vector<vector<long long>> st;
    SparseTable(const vector<long long>& a) {
        n = (int)a.size();
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; ++i) {
            lg[i] = lg[i / 2] + 1;
        }
        LOG = lg[n] + 1;
        st.assign(LOG, vector<long long>(n));
        st[0] = a;
        for (int k = 1; k < LOG; ++k) {
            int len = 1 << k;
            int half = len >> 1;
            for (int i = 0; i + len <= n; ++i) {
                st[k][i] = min(
                    st[k - 1][i],
                    st[k - 1][i + half]
                );
            }
        }
    }
    long long query(int l, int r) const {
        int len = r - l + 1;
        int k = lg[len];
        return min(
            st[k][l],
            st[k][r - (1 << k) + 1]
        );
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<long long> a(n);
    for (auto &x : a) cin >> x;
    SparseTable st(a);
    while (q--) {
        int l, r;
        cin >> l >> r;
        --l; --r;
        cout << st.query(l, r) << '\n';
    }
    return 0;
}