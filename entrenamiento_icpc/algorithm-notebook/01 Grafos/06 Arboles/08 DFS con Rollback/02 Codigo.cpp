#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<vector<int>> g(n);
    for (int v = 1; v < n; ++v) {
        int p;
        cin >> p;
        --p;
        g[p].push_back(v);
        g[v].push_back(p);
    }
    vector<long long> value(n);
    for (auto &x : value) cin >> x;
    vector<int> answer(n);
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
        int pos = lower_bound(
            tails.begin(),
            tails.end(),
            value[cur.u]
        ) - tails.begin();
        bool appended = (pos == (int)tails.size());
        long long old = 0;
        if (appended) {
            tails.push_back(value[cur.u]);
        } else {
            old = tails[pos];
            tails[pos] = value[cur.u];
        }
        answer[cur.u] = (int)tails.size();
        st.push_back({
            cur.u, cur.p, 1, pos, old, appended
        });
        for (int i = (int)g[cur.u].size() - 1; i >= 0; --i) {
            int v = g[cur.u][i];
            if (v == cur.p) continue;
            st.push_back({
                v, cur.u, 0, -1, 0, false
            });
        }
    }
    return 0;
}