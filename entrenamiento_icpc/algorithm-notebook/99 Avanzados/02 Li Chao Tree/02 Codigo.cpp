#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
const i128 INF128 = (i128(1) << 120);
struct Line {
    ll m = 0, b = 0;
    bool empty = true;
    i128 eval(ll x) const {
        if (empty) return INF128;
        return (i128)m * x + b;
    }
};
struct LiChao {
    struct Node {
        Line line;
        int left = -1;
        int right = -1;
    };
    ll lo, hi;
    vector<Node> tree;
    LiChao(ll lo, ll hi) : lo(lo), hi(hi) {
        tree.push_back(Node{});
    }
    int newNode() {
        tree.push_back(Node{});
        return (int)tree.size() - 1;
    }
    void addLine(Line nw) {
        nw.empty = false;
        addLine(0, lo, hi, nw);
    }
    void addLine(int node, ll l, ll r, Line nw) {
        ll mid = l + (r - l) / 2;
        if (tree[node].line.empty) {
            tree[node].line = nw;
            return;
        }
        bool leftBetter = nw.eval(l) < tree[node].line.eval(l);
        bool midBetter = nw.eval(mid) < tree[node].line.eval(mid);
        if (midBetter) {
            swap(tree[node].line, nw);
        }
        if (l == r) return;
        if (leftBetter != midBetter) {
            if (tree[node].left == -1) {
                tree[node].left = newNode();
            }
            addLine(tree[node].left, l, mid, nw);
        } else {
            if (tree[node].right == -1) {
                tree[node].right = newNode();
            }
            addLine(tree[node].right, mid + 1, r, nw);
        }
    }
    i128 query(ll x) const {
        return query(0, lo, hi, x);
    }
    i128 query(int node, ll l, ll r, ll x) const {
        if (node == -1) return INF128;
        i128 ans = tree[node].line.eval(x);
        if (l == r) return ans;
        ll mid = l + (r - l) / 2;
        if (x <= mid) {
            if (tree[node].left != -1) {
                ans = min(ans, query(tree[node].left, l, mid, x));
            }
        } else {
            if (tree[node].right != -1) {
                ans = min(ans, query(tree[node].right, mid + 1, r, x));
            }
        }
        return ans;
    }
};
void print128(i128 x) {
    if (x < 0) {
        cout << '-';
        x = -x;
    }
    if (x == 0) {
        cout << 0;
        return;
    }
    string s;
    while (x) {
        s.push_back(char('0' + x % 10));
        x /= 10;
    }
    reverse(s.begin(), s.end());
    cout << s;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll L, R;
    int q;
    cin >> L >> R >> q;
    LiChao lc(L, R);
    while (q--) {
        int type;
        cin >> type;
        if (type == 1) {
            ll m, b;
            cin >> m >> b;
            lc.addLine({m, b, false});
        } else {
            ll x;
            cin >> x;
            i128 ans = lc.query(x);
            if (ans == INF128) {
                cout << "EMPTY\n";
            } else {
                print128(ans);
                cout << '\n';
            }
        }
    }
    return 0;
}