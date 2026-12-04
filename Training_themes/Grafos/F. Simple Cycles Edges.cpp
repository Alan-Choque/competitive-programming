/**
 * Author: Alan Choque / lounger
 * Task: F. Simple Cycles Edges
 * Date: 8/9/2026 9:06:27 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <vector>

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

vector<vii> g;
vi parentNodo;
vi parentArista;
vector<bool> visited;
int timer = 0;
vi tin;
set<int> nodosciclos;
vi conteo;

void dfs(int u, int padreArista){
    visited[u] = true;
    tin[u] = ++timer;
    for(auto [v, aristav] : g[u]){
        if(aristav == padreArista)  continue;
        if(!visited[v]){
            parentNodo[v] = u;
            parentArista[v] = aristav;
            dfs(v, aristav);
        }else if(tin[v] < tin[u]){
            conteo[aristav]++;
            for(int actual = u; actual != v; actual = parentNodo[actual]){
                conteo[parentArista[actual]]++;
            }
        }
    }
}


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    g.resize(n);
    tin.assign(n,  0);
    visited.assign(n, false);
    parentNodo.assign(n, -1);
    parentArista.assign(n, -1);
    conteo.assign(m + 1, 0);
    fore(i, m){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb({v, i + 1});
        g[v].pb({u, i + 1});
    }
    fore(i ,n){
        if(!visited[i]){
            dfs(i, -1);
        }
    }
    vi aristasvalidas;
    for(int i = 1; i <= m; i++){
        if(conteo[i] == 1){
            aristasvalidas.pb(i);
        }
    }
    cout << SIZE(aristasvalidas);
    cout << endl;
    out(aristasvalidas);
    cout << endl;
}
