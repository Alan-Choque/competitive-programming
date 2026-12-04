#include <bits/stdc++.h>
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
#define in(v) for(auto &i : v) cin >> i;
#define out(v) for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  
#define SIZE(v) (int)v.size()
using uaa =  unsigned long long;

vvi g;
string s;
set<pair<uaa, uaa>> st;

const uaa B1 = 911382323ull;
const uaa B2 = 972663749ull;

void dfs(int u, int p, uaa h1, uaa h2) {
    h1 = h1 * B1 + (unsigned long long)(s[u - 1]);
    h2 = h2 * B2 + (unsigned long long)(s[u - 1]);
    st.insert({h1, h2});
    for (int v : g[u]) {
        if (v == p) continue;
        dfs(v, u, h1, h2);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    cin >> s;
    g.assign(n + 1, {});
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        cin >> u >> v;
        g[u].push_back(v);
        g[v].push_back(u);
    }
    for (int ini = 1; ini <= n; ini++) {
        dfs(ini, 0, 0, 0);
    }
    cout << st.size() << '\n';
    return 0;
}
