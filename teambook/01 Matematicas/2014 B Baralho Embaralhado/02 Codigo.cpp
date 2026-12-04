#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int p;
    cin >> p;
    int n = p / 2;
    vector<int> to(p);
    for (int i = 0; i < n; i++) {
        to[n + i] = 2 * i;
        to[i] = 2 * i + 1;
    }
    vector<int> vis(p, 0);
    ll ans = 1;
    for (int i = 0; i < p; i++) {
        if (vis[i]) continue;
        int u = i;
        ll len = 0;
        while (!vis[u]) {
            vis[u] = 1;
            u = to[u];
            len++;
        }
        ans = lcm(ans, len);
    }
    cout << ans << '\n';
}