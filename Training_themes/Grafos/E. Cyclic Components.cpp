/**
 * Author: Alan Choque / lounger
 * Task: E. Cyclic Components
 * Date: 8/9/2026 1:08:17 AM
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
vi degree;
vector<bool> visited;
bool has = true;

void dfs(int u){
    visited[u] = true;
    if(degree[u] != 2){
        has = false;
    }
    for(int v : g[u]){
        if(!visited[v]){
            dfs(v);
        }
    }

}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    g.resize(n);
    visited.assign(n, false);
    degree.assign(n, 0);
    int componentes = 0;
    fore(i, m){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb(v);
        g[v].pb(u);
        degree[u]++;
        degree[v]++;
    }
    fore(i, n){
        if(!visited[i]){
            has = true;
            dfs(i);
            if(has){
                componentes++;
            }
        }
    }
    cout << componentes << endl;
}
