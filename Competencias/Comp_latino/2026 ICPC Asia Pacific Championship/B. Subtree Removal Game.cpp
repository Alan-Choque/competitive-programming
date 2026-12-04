/**
 * Author: Alan Choque / zoryn
 * Task: B. Subtree Removal Game
 * Date: 3/8/2026 1:55:25 AM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>

using namespace std;

#define ll long long
#define pb push_back
#define mp make_pair
#define ff first
#define ss second
#define vi vector<int>
#define vl vector<ll>
#define pii pair<int, int>
#define pll pair<ll, ll>
#define vii vector<pii>
#define vll vector<pll>
#define vvi vector<vi>
#define vvl vector<vl>
#define in for(auto &i : v) cin >> i;
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  

const int MAXN = 500005;
vi adj[MAXN];
int dp[MAXN];

void dfs(int u, int p_parity) {
    int k = adj[u].size();
    if (k == 0) {
        dp[u] = u;
        return;
    }
    int child_parity = (p_parity + k - 1) % 2;
    vi vals;
    for (int v : adj[u]) {
        dfs(v, child_parity);
        vals.pb(dp[v]);
    }
    sort(all(vals));
    int idx;
    if (p_parity == 0) {
        idx = (k - 1) / 2;
    } else {
        idx = k / 2;
    }
    dp[u] = vals[idx];
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    for (int i = 2; i <= n; i++) {
        int p;
        cin >> p;
        adj[p].pb(i);
    }
    dfs(1, 0);
    cout << dp[1] << "\n";
    return 0;
}
