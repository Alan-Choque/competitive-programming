#include <bits/stdc++.h>
using namespace std;
struct Event {
    int u, p;
    bool exit;
    int pos;
    long long old;
    bool appended;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    vector<vector<int>> g(n);
    for (int i = 1; i < n; ++i) {
        int p;
        cin >> p;
        --p;
        g[i].push_back(p);
        g[p].push_back(i);
    }
    vector<long long> val(n);
    for (auto &x : val) cin >> x;
    vector<int> ans(n, 0);
    vector<long long> tails;
    struct Frame {
        int u, p, state;
        int pos;
        long long old;
        bool appended;
    };
    vector<Frame> st;
    st.push_back({0, -1, 0, -1, 0, false});
    while (!st.empty()) {
        Frame cur = st.back();
        st.pop_back();
        if (cur.state == 1) {
            if (cur.appended) {
                tails.pop_back();
            } else {
                tails[cur.pos] = cur.old;
            }
            continue;
        }
        int pos = lower_bound(tails.begin(), tails.end(), val[cur.u]) - tails.begin();
        bool appended = (pos == (int)tails.size());
        long long old = 0;
        if (appended) {
            tails.push_back(val[cur.u]);
        } else {
            old = tails[pos];
            tails[pos] = val[cur.u];
        }
        ans[cur.u] = (int)tails.size();
        st.push_back({cur.u, cur.p, 1, pos, old, appended});
        for (int i = (int)g[cur.u].size() - 1; i >= 0; --i) {
            int v = g[cur.u][i];
            if (v == cur.p) continue;
            st.push_back({v, cur.u, 0, -1, 0, false});
        }
    }
    for (int i = 1; i < n; ++i) {
        if (i > 1) cout << ' ';
        cout << ans[i];
    }
    cout << '\n';
}