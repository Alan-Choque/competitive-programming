/**
 * Author: Alan Choque / lounger
 * Task: Round Trip II
 * Date: 8/12/2026 9:21:40 PM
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

vvi g;
vi visited;
vi parent;
int ini = -1, fin = -1;

bool dfs(int u){
    visited[u] = 1;
    for(int v : g[u]){
        if(visited[v] == 2) continue;
        if(visited[v] == 1){
            ini = v;
            fin = u;
            return true;
        }else{
            parent[v] = u;
            if(dfs(v)) return true;
        }
    }
    visited[u] = 2;
    return false;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    g.resize(n);
    visited.assign(n, 0);
    parent.assign(n, -1);
    fore(i, m){
        int u, v;
        cin >> u >> v;
        u--, v--;
        g[u].pb(v);
    }
    fore(i, n){
        if(visited[i] == 0){
            if(dfs(i)) break;
        }
    }
    if(ini == -1){
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    vi path;
    path.pb(ini + 1);
    for(int v = fin; v != ini; v = parent[v]){
        path.pb(v + 1);
    }
    path.pb(ini + 1);
    reverse(all(path));
    cout << SIZE(path) << endl;
    out(path);
}
