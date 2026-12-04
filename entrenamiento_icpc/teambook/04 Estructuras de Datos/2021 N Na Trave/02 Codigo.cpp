#include <bits/stdc++.h>
using namespace std;
struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick(int n = 0) : n(n), bit(n + 1, 0) {}
    void add(int idx, int val) {
        for (; idx <= n; idx += idx & -idx)
            bit[idx] += val;
    }
    int sum(int idx) const {
        int res = 0;
        for (; idx > 0; idx -= idx & -idx)
            res += bit[idx];
        return res;
    }
    int rangeSum(int l, int r) const {
        if (l > r) return 0;
        return sum(r) - sum(l - 1);
    }
};
struct Query {
    int p;
    int l, r;
    int id;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Y, N;
    cin >> Y >> N;
    vector<int> x(Y + 1);
    for (int y = 1; y <= Y; ++y) {
        cin >> x[y];
    }
    vector<int> answer(N, 0);
    vector<Query> queries;
    queries.reserve(N);
    for (int i = 0; i < N; ++i) {
        int a, p, f;
        cin >> a >> p >> f;
        if (p <= x[a] || f == 0) {
            answer[i] = 0;
            continue;
        }
        queries.push_back({
            p,
            a + 1,
            a + f,
            i
        });
    }
    vector<pair<int,int>> years;
    years.reserve(Y);
    for (int y = 1; y <= Y; ++y) {
        years.push_back({x[y], y});
    }
    sort(years.begin(), years.end(), greater<pair<int,int>>());
    sort(queries.begin(), queries.end(), [](const Query& a, const Query& b) {
        return a.p > b.p;
    });
    Fenwick fw(Y);
    int ptr = 0;
    for (const Query& q : queries) {
        while (ptr < Y && years[ptr].first >= q.p) {
            fw.add(years[ptr].second, 1);
            ++ptr;
        }
        answer[q.id] = fw.rangeSum(q.l, q.r);
    }
    for (int ans : answer) {
        cout << ans << '\n';
    }
}