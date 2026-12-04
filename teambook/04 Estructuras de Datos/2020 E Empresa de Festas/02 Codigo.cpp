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
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    vector<int> age(N), manager(N);
    vector<vector<int>> children(N);
    for (int i = 0; i < N; ++i) {
        cin >> age[i] >> manager[i];
        --manager[i];
        if (i != 0) {
            children[manager[i]].push_back(i);
        }
    }
    const int LOG = 18;
    vector<array<int, LOG>> up(N);
    up[0].fill(0);
    vector<int> order;
    order.reserve(N);
    order.push_back(0);
    for (int qi = 0; qi < (int)order.size(); ++qi) {
        int u = order[qi];
        for (int v : children[u]) {
            up[v][0] = u;
            for (int k = 1; k < LOG; ++k) {
                up[v][k] = up[up[v][k - 1]][k - 1];
            }
            order.push_back(v);
        }
    }
    vector<vector<int>> partyL(N);
    for (int q = 0; q < M; ++q) {
        int O, L, R;
        cin >> O >> L >> R;
        --O;
        int s = O;
        for (int k = LOG - 1; k >= 0; --k) {
            int a = up[s][k];
            if (a != s && age[a] <= R) {
                s = a;
            }
        }
        // Root can equal its own ancestor in the table.
        if (s != 0 && age[up[s][0]] <= R) {
            s = up[s][0];
        }
        partyL[s].push_back(L);
    }
    const int MAXAGE = 100000;
    Fenwick fw(MAXAGE);
    vector<int> answer(N, 0);
    struct Event {
        int u;
        bool exit;
    };
    vector<Event> st;
    st.push_back({0, false});
    while (!st.empty()) {
        Event ev = st.back();
        st.pop_back();
        int u = ev.u;
        if (!ev.exit) {
            for (int L : partyL[u]) {
                fw.add(L, +1);
            }
            answer[u] = fw.sum(age[u]);
            st.push_back({u, true});
            for (int i = (int)children[u].size() - 1; i >= 0; --i) {
                st.push_back({children[u][i], false});
            }
        } else {
            for (int L : partyL[u]) {
                fw.add(L, -1);
            }
        }
    }
    for (int i = 0; i < N; ++i) {
        if (i) cout << ' ';
        cout << answer[i];
    }
    cout << '\n';
}