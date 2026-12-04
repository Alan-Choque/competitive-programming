#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
const ll BASE = 5782344LL;
struct Enemy {
    ll l, r;
    int id;
};
struct SegTree {
    int n;
    vector<ll> mx;
    vector<Enemy>* a;
    SegTree(vector<Enemy>& arr) : n((int)arr.size()), mx(4 * max(1, (int)arr.size())), a(&arr) {
        if (n) build(1, 0, n - 1);
    }
    void build(int p, int l, int r) {
        if (l == r) {
            mx[p] = (*a)[l].r;
            return;
        }
        int m = (l + r) / 2;
        build(p * 2, l, m);
        build(p * 2 + 1, m + 1, r);
        mx[p] = max(mx[p * 2], mx[p * 2 + 1]);
    }
    void collect(int qr, ll minR, vector<int>& ids) const {
        if (n == 0 || qr < 0) return;
        qr = min(qr, n - 1);
        collect(1, 0, n - 1, qr, minR, ids);
    }
    void collect(
        int p, int l, int r,
        int qr, ll minR,
        vector<int>& ids
    ) const {
        if (l > qr || mx[p] < minR) return;
        if (l == r) {
            ids.push_back((*a)[l].id);
            return;
        }
        int m = (l + r) / 2;
        collect(p * 2, l, m, qr, minR, ids);
        if (m + 1 <= qr) {
            collect(p * 2 + 1, m + 1, r, qr, minR, ids);
        }
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    cin >> N >> Q;
    vector<Enemy> enemies(N);
    for (int i = 0; i < N; ++i) {
        ll x, y;
        cin >> x >> y;
        enemies[i] = {
            2 * y - x,
            2 * y + x,
            i + 1
        };
    }
    sort(enemies.begin(), enemies.end(), [](const Enemy& a, const Enemy& b) {
        if (a.l != b.l) return a.l < b.l;
        return a.r < b.r;
    });
    vector<ll> lefts(N);
    for (int i = 0; i < N; ++i) {
        lefts[i] = enemies[i].l;
    }
    SegTree seg(enemies);
    vector<ll> pw(N + 1, 1);
    for (int i = 1; i <= N; ++i) {
        pw[i] = pw[i - 1] * BASE % MOD;
    }
    ll previous = 0;
    while (Q--) {
        ll a, b;
        cin >> a >> b;
        ll xm = -1 - ((previous + a) % MOD);
        ll ym = (previous + b) % MOD;
        ll L = 2 * ym + xm;
        ll R = 2 * ym - xm;
        int qr =
            upper_bound(lefts.begin(), lefts.end(), R) -
            lefts.begin() - 1;
        vector<int> ids;
        seg.collect(qr, L, ids);
        sort(ids.begin(), ids.end());
        ll score = 0;
        for (int j = 0; j < (int)ids.size(); ++j) {
            score = (
                score +
                (ll)ids[j] * pw[j]
            ) % MOD;
        }
        cout << score << '\n';
        previous = score;
    }
}