/**
 * Author: Alan Choque / lounger
 * Task: Round Trip
 * Date: 8/8/2026 9:31:19 PM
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

vector<bool> visited;
vvi g;
vi parent;
int target = -1;
int ini = -1;

bool dfs(int u, int padre){
    visited[u] = true;
    for(int v : g[u]){
        if(v == padre) continue;
        if(!visited[v]){
            parent[v] = u;
            if(dfs(v, u)) return true;
        }else{
            ini = v;
            target = u;
            return true;
        }
    }
    return false;
}


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    g.resize(n);
    visited.assign(n, false);
    parent.assign(n, -1);
    fore(i, m){
        int u, v;
        cin >> u >> v;
        u-- ;v--;
        g[u].pb(v);
        g[v].pb(u);
    }
    fore(i, n){
        if(!visited[i]){
            if(dfs(i, -1)) break;
        }
    }
    vi ciclo;
    if(ini == -1){
        cout << "IMPOSSIBLE\n";
        return 0;
    }else{
        ciclo.pb(ini + 1);
        for(int v = target; v != ini; v = parent[v]){
            ciclo.pb(v + 1);
        }
        ciclo.pb(ini + 1);
        cout << SIZE(ciclo) << endl;\
        out(ciclo);
        cout << endl;
    }
}
