/**
 * Author: Alan Choque / lounger
 * Task: E. Pizzas
 * Date: 9/5/2026 5:07:28 PM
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
#define in(v) for(auto &i : v) cin >> i;
#define out(v) for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  
#define SIZE(v) (int)v.size()
ll MOD = 1e9 + 7;
vector<bool> vis;
vvi g;

ll dfs(int u){
    ll sz = 1;
    vis[u] = true;
    for(int v : g[u]){
        if(!vis[v]){
            sz += dfs(v);
        }
    }
    return sz;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    g.resize(n);
    fore(i, m){
        int u, v;
        cin >>u >> v;
        u--; v--;
        g[u].pb(v);
        g[v].pb(u);
    }
    vis.assign(n, false);
    ll res = 1LL;
    fore(i, n){
        if(!vis[i]){
            res = (res * (dfs(i) % MOD)) % MOD;
        }
    }
    cout << res << endl;
}
