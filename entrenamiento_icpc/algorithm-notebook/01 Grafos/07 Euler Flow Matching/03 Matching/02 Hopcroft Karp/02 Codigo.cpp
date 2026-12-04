#include <bits/stdc++.h>
using namespace std;
struct HopcroftKarp {
    int n, m;
    vector<vector<int>> g;
    vector<int> dist, matchL, matchR;
    HopcroftKarp(int n, int m) :
        n(n), m(m), g(n),
        dist(n), matchL(n, -1), matchR(m, -1) {}
    void addEdge(int u, int v) {
        g[u].push_back(v);
    }
    bool bfs() {
        queue<int> q;
        bool found = false;
        for (int u = 0; u < n; ++u) {
            if (matchL[u] == -1) {
                dist[u] = 0;
                q.push(u);
            } else {
                dist[u] = -1;
            }
        }
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : g[u]) {
                int u2 = matchR[v];
                if (u2 == -1) {
                    found = true;
                } else if (dist[u2] == -1) {
                    dist[u2] = dist[u] + 1;
                    q.push(u2);
                }
            }
        }
        return found;
    }
    bool dfs(int u) {
        for (int v : g[u]) {
            int u2 = matchR[v];
            if (u2 == -1 ||
                (dist[u2] == dist[u] + 1 && dfs(u2))) {
                matchL[u] = v;
                matchR[v] = u;
                return true;
            }
        }
        dist[u] = -1;
        return false;
    }
    int maxMatching() {
        int ans = 0;
        while (bfs()) {
            for (int u = 0; u < n; ++u) {
                if (matchL[u] == -1 && dfs(u)) {
                    ++ans;
                }
            }
        }
        return ans;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int nLeft, nRight, e;
    cin >> nLeft >> nRight >> e;
    HopcroftKarp hk(nLeft, nRight);
    while (e--) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        hk.addEdge(u, v);
    }
    cout << hk.maxMatching() << '\n';
    return 0;
}