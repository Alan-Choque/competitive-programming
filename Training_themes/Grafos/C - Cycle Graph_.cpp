/**
 * Author: Alan Choque / lounger
 * Task: C - Cycle Graph?
 * Date: 8/8/2026 4:35:20 PM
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
int nodos = 0;
bool has = false;
void dfs(int u){
    visited[u] = true;
    nodos++;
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
    visited.assign(n, false);
    g.resize(n);
    vi degree(n, 0);
    if(n != m){
        cout << "No\n";
        return 0;
    }
    fore(i, m){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb(v);
        g[v].pb(u);
        degree[v]++;
        degree[u]++;
    }
    fore(i, n){
        if(degree[i] != 2){
            cout << "No\n";
            return 0;
        }
    }
    dfs(0);
    if(nodos == n){
        cout << "Yes\n";
    }else{
        cout << "No\n";
    }
}
