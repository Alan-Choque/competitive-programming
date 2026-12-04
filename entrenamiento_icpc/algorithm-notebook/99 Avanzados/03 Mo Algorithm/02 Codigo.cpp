#include <bits/stdc++.h>
using namespace std;
// Ejemplo: cantidad de valores distintos en [l,r].
struct Query {
    int l, r, id, block;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> a(n), vals;
    for (int &x : a) {
        cin >> x;
        vals.push_back(x);
    }
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    for (int &x : a) {
        x = lower_bound(vals.begin(), vals.end(), x) - vals.begin();
    }
    int B = max(1, (int)sqrt(n));
    vector<Query> queries(q);
    for (int i = 0; i < q; ++i) {
        int l, r;
        cin >> l >> r;
        --l; --r;
        queries[i] = {l, r, i, l / B};
    }
    sort(queries.begin(), queries.end(), [](const Query& a, const Query& b) {
        if (a.block != b.block) {
            return a.block < b.block;
        }
        if (a.block & 1) {
            return a.r > b.r;
        }
        return a.r < b.r;
    });
    vector<int> freq(vals.size(), 0);
    vector<int> ans(q);
    int distinct = 0;
    int L = 0, R = -1;
    auto add = [&](int idx) {
        if (freq[a[idx]]++ == 0) {
            ++distinct;
        }
    };
    auto remove = [&](int idx) {
        if (--freq[a[idx]] == 0) {
            --distinct;
        }
    };
    for (auto qu : queries) {
        while (L > qu.l) add(--L);
        while (R < qu.r) add(++R);
        while (L < qu.l) remove(L++);
        while (R > qu.r) remove(R--);
        ans[qu.id] = distinct;
    }
    for (int x : ans) {
        cout << x << '\n';
    }
    return 0;
}