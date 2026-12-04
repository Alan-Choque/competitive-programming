#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int nLeft, nRight, m;
    cin >> nLeft >> nRight >> m;
    vector<vector<int>> g(nLeft);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
    }
    vector<int> matchR(nRight, -1);
    vector<int> seen(nLeft);
    int timer = 0;
    function<bool(int)> dfs = [&](int u) {
        if (seen[u] == timer) return false;
        seen[u] = timer;
        for (int v : g[u]) {
            if (matchR[v] == -1 || dfs(matchR[v])) {
                matchR[v] = u;
                return true;
            }
        }
        return false;
    };
    int matching = 0;
    for (int u = 0; u < nLeft; ++u) {
        ++timer;
        if (dfs(u)) ++matching;
    }
    cout << matching << '\n';
    return 0;
}