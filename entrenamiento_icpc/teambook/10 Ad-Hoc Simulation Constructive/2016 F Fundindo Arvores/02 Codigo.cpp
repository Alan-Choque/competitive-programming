#include <bits/stdc++.h>
using namespace std;
struct Stats {
    int nodes;
    int rootChain;
    int maxChain;
};
Stats readTree(bool rightTree) {
    int n; cin >> n;
    vector<int> central(n + 1, 0);
    for (int i = 0; i < n; ++i) {
        int u, a, b;
        cin >> u >> a >> b;
        // Arbol zurdo:  u, hijoIzquierdo, hijoCentral.
        // Arbol diestro: u, hijoCentral, hijoDerecho.
        central[u] = rightTree ? a : b;
    }
    vector<int> len(n + 1, 0);
    int maxChain = 0;
    for (int start = 1; start <= n; ++start) {
        if (len[start] != 0) {
            maxChain = max(maxChain, len[start]);
            continue;
        }
        vector<int> path;
        int u = start;
        while (u != 0 && len[u] == 0) {
            path.push_back(u);
            u = central[u];
        }
        int cur = (u == 0 ? 0 : len[u]);
        while (!path.empty()) {
            int v = path.back();
            path.pop_back();
            len[v] = ++cur;
            maxChain = max(maxChain, len[v]);
        }
    }
    return {n, len[1], maxChain};
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Stats leftTree = readTree(false);
    Stats rightTree = readTree(true);
    int overlap = max(
        min(leftTree.rootChain, rightTree.maxChain),
        min(rightTree.rootChain, leftTree.maxChain)
    );
    cout
        << leftTree.nodes
        + rightTree.nodes
        - overlap
        << '\n';
}