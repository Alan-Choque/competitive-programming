#include <bits/stdc++.h>
using namespace std;
struct Node {
    int left = 0;
    int right = 0;
    int sum = 0;
};
vector<Node> st(1);
int update(int prev, int l, int r, int pos) {
    int cur = (int)st.size();
    st.push_back(st[prev]);
    ++st[cur].sum;
    if (l != r) {
        int m = (l + r) / 2;
        if (pos <= m) {
            st[cur].left = update(st[prev].left, l, m, pos);
        } else {
            st[cur].right = update(st[prev].right, m + 1, r, pos);
        }
    }
    return cur;
}
int kth(
    int leftRoot,
    int rightRoot,
    int l,
    int r,
    int k
) {
    if (l == r) return l;
    int leftCount =
        st[st[rightRoot].left].sum
        - st[st[leftRoot].left].sum;
    int m = (l + r) / 2;
    if (k <= leftCount) {
        return kth(
            st[leftRoot].left,
            st[rightRoot].left,
            l, m, k
        );
    }
    return kth(
        st[leftRoot].right,
        st[rightRoot].right,
        m + 1, r,
        k - leftCount
    );
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<int> a(n), values;
    for (int &x : a) {
        cin >> x;
        values.push_back(x);
    }
    sort(values.begin(), values.end());
    values.erase(
        unique(values.begin(), values.end()),
        values.end()
    );
    int V = (int)values.size();
    st.reserve((n + 5) * 25);
    vector<int> root(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        int pos = lower_bound(
            values.begin(),
            values.end(),
            a[i - 1]
        ) - values.begin();
        root[i] = update(
            root[i - 1],
            0,
            V - 1,
            pos
        );
    }
    while (q--) {
        int l, r, k;
        cin >> l >> r >> k;
        int pos = kth(
            root[l - 1],
            root[r],
            0,
            V - 1,
            k
        );
        cout << values[pos] << '\n';
    }
    return 0;
}