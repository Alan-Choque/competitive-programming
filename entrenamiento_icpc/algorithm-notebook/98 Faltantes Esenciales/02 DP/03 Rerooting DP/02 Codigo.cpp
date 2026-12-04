#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int n;
vector<vector<int>> g;
vector<int> sub;
vector<ll> ans;
void dfs1(int u, int p, int depth) {
    sub[u] = 1;
    ans[0] += depth;
    for (int v : g[u]) {
        if (v == p) continue;
        dfs1(v, u, depth + 1);
        sub[u] += sub[v];
    }
}
void dfs2(int u, int p) {
    for (int v : g[u]) {
        if (v == p) continue;
        ans[v] =
            ans[u]
            - sub[v]
            + (n - sub[v]);
        dfs2(v, u);
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    g.assign(n, {});
    for (int i = 0; i + 1 < n; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    sub.assign(n, 0);
    ans.assign(n, 0);
    dfs1(0, -1, 0);
    dfs2(0, -1);
    for (ll x : ans) {
        cout << x << '\n';
    }
    return 0;
}