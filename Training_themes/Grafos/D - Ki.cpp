/**
 * Author: Alan Choque / lounger
 * Task: D - Ki
 * Date: 9/17/2026 1:17:48 AM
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

int n;
vvi g;
vi depth;
void dfs(int u, int p){
    for(int v : g[u]){
        if(v == p) continue;
        depth[v] += depth[u];
        dfs(v, u);
    }
}


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int  q;
    cin >> n >> q;
    g.resize(n);
    depth.resize(n, 0);
    fore(i, n - 1){
        int u, v;
        cin >>u >> v;
        u--; v--;
        g[u].pb(v);
        g[v].pb(u);
    }
    fore(i ,q){
        int nodo, op;
        cin >> nodo >> op;
        nodo--;
        depth[nodo] += op;
    }
    dfs(0, -1);
    out(depth);
}
