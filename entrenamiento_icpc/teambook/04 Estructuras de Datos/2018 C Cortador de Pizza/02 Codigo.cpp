#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick(int n = 0) : n(n), bit(n + 1, 0) {}
    void add(int idx, int val) {
        for (++idx; idx <= n; idx += idx & -idx)
            bit[idx] += val;
    }
    int sumPrefix(int idx) const {
        int res = 0;
        for (++idx; idx > 0; idx -= idx & -idx)
            res += bit[idx];
        return res;
    }
};
ll countInversions(vector<pair<ll,ll>> a) {
    sort(a.begin(), a.end());
    vector<ll> vals;
    vals.reserve(a.size());
    for (auto [x, y] : a) vals.push_back(y);
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    Fenwick fw((int)vals.size());
    ll inv = 0;
    int seen = 0;
    for (auto [x, y] : a) {
        int p = lower_bound(vals.begin(), vals.end(), y) - vals.begin();
        int leq = fw.sumPrefix(p);
        inv += seen - leq;
        fw.add(p, 1);
        ++seen;
    }
    return inv;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll X, Y;
    cin >> X >> Y;
    int H, V;
    cin >> H >> V;
    vector<pair<ll,ll>> horizontal(H), vertical(V);
    for (auto &[a, b] : horizontal) cin >> a >> b;
    for (auto &[a, b] : vertical) cin >> a >> b;
    ll intersections =
        1LL * H * V +
        countInversions(horizontal) +
        countInversions(vertical);
    ll pieces = 1LL + H + V + intersections;
    cout << pieces << '\n';
}