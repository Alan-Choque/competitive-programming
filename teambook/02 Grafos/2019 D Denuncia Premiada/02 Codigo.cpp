#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<vector<int>> child(n);
    for (int v = 1; v < n; ++v) {
        int p;
        cin >> p;
        --p;
        child[p].push_back(v);
    }
    vector<int> order;
    order.reserve(n);
    vector<int> st = {0};
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);
        for (int v : child[u]) st.push_back(v);
    }
    vector<int> dp(n, 1);
    vector<int> chains;
    chains.reserve(n);
    for (int it = n - 1; it >= 0; --it) {
        int u = order[it];
        int best = 0;
        for (int v : child[u]) {
            if (dp[v] > best) {
                if (best) chains.push_back(best);
                best = dp[v];
            } else {
                chains.push_back(dp[v]);
            }
        }
        dp[u] = best + 1;
    }
    chains.push_back(dp[0]);
    sort(chains.rbegin(), chains.rend());
    long long ans = 0;
    for (int i = 0; i < min<int>(k, chains.size()); ++i)
        ans += chains[i];
    cout << ans << '\n';
}