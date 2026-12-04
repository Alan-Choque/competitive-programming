#include <bits/stdc++.h>
using namespace std;
struct Node {
    int l = 0, r = 0, sum = 0;
};
vector<Node> st(1);
int update(int prev, int l, int r, int pos) {
    int cur = (int)st.size();
    st.push_back(st[prev]);
    st[cur].sum++;
    if (l != r) {
        int m = (l + r) >> 1;
        if (pos <= m) st[cur].l = update(st[prev].l, l, m, pos);
        else st[cur].r = update(st[prev].r, m + 1, r, pos);
    }
    return cur;
}
int countLE(int leftRoot, int rightRoot, int l, int r, int x) {
    if (x < l) return 0;
    if (r <= x) return st[rightRoot].sum - st[leftRoot].sum;
    int m = (l + r) >> 1;
    int ans = countLE(st[leftRoot].l, st[rightRoot].l, l, m, x);
    if (x > m) ans += countLE(st[leftRoot].r, st[rightRoot].r, m + 1, r, x);
    return ans;
}
int kth(int leftRoot, int rightRoot, int l, int r, int k) {
    if (l == r) return l;
    int leftCount = st[st[rightRoot].l].sum - st[st[leftRoot].l].sum;
    int m = (l + r) >> 1;
    if (k <= leftCount) return kth(st[leftRoot].l, st[rightRoot].l, l, m, k);
    return kth(st[leftRoot].r, st[rightRoot].r, m + 1, r, k - leftCount);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> p(n + 1);
    for (int i = 1; i <= n; ++i) cin >> p[i];
    vector<int> state(n + 1, 0), pos(n + 1, -1), mn(n + 1, n + 1);
    for (int s = 1; s <= n; ++s) {
        if (state[s]) continue;
        vector<int> path;
        int u = s;
        while (state[u] == 0) {
            state[u] = 1;
            pos[u] = (int)path.size();
            path.push_back(u);
            u = p[u];
        }
        if (state[u] == 1) {
            int at = pos[u];
            int cycMin = n + 1;
            for (int i = at; i < (int)path.size(); ++i)
                cycMin = min(cycMin, path[i]);
            for (int i = at; i < (int)path.size(); ++i)
                mn[path[i]] = cycMin;
            for (int i = at - 1; i >= 0; --i) {
                int v = path[i];
                mn[v] = min(v, mn[p[v]]);
            }
        } else {
            for (int i = (int)path.size() - 1; i >= 0; --i) {
                int v = path[i];
                mn[v] = min(v, mn[p[v]]);
            }
        }
        for (int v : path) {
            state[v] = 2;
            pos[v] = -1;
        }
    }
    vector<int> root(n + 1, 0);
    st.reserve((n + 5) * 20);
    for (int i = 1; i <= n; ++i)
        root[i] = update(root[i - 1], 1, n, mn[i]);
    while (q--) {
        int l, r;
        cin >> l >> r;
        int len = r - l + 1;
        int k = (len + 1) / 2;
        int x = kth(root[l - 1], root[r], 1, n, k);
        int highCnt = countLE(root[l - 1], root[r], 1, n, x);
        int bestX = x;
        int bestDiff = abs(2 * highCnt - len);
        if (x > 1) {
            int lowCnt = countLE(root[l - 1], root[r], 1, n, x - 1);
            int lowX = (lowCnt == 0 ? 1 : kth(root[l - 1], root[r], 1, n, lowCnt));
            int diff = abs(2 * lowCnt - len);
            if (diff < bestDiff || (diff == bestDiff && lowX < bestX)) {
                bestDiff = diff;
                bestX = lowX;
            }
        }
        cout << bestX << '\n';
    }
}