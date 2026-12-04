#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Fenwick {
    int n;
    vector<ll> bit;
    Fenwick(int n) : n(n), bit(n + 1, 0) {}
    void add(int idx, ll delta) {
        for (++idx; idx <= n; idx += idx & -idx) {
            bit[idx] += delta;
        }
    }
    ll sumPrefix(int idx) const {
        ll ans = 0;
        for (++idx; idx > 0; idx -= idx & -idx) {
            ans += bit[idx];
        }
        return ans;
    }
    ll rangeSum(int l, int r) const {
        if (l > r) return 0;
        ll ans = sumPrefix(r);
        if (l > 0) ans -= sumPrefix(l - 1);
        return ans;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    Fenwick fw(n);
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int idx;
            long long delta;
            cin >> idx >> delta;
            --idx;
            fw.add(idx, delta);
        } else {
            int l, r;
            cin >> l >> r;
            --l; --r;
            cout << fw.rangeSum(l, r) << '\n';
        }
    }
    return 0;
}