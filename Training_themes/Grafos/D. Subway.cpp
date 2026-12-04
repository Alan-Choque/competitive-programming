/**
 * Author: Alan Choque / lounger
 * Task: D. Subway
 * Date: 8/9/2026 4:04:00 PM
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
vector<bool> visited;
vi dist;
vi parent;
int ini, fin;

bool dfs(int u, int padre){
    visited[u] = true;
    for(int v : g[u]){
        if(v == padre) continue;
        if(!visited[v]){
            parent[v] = u;
            if(dfs(v, u)) return true;
        }
        else{
            ini = v;
            fin = u;
            return true;
        }
    }
    return false;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    g.resize(n);
    visited.assign(n, false);
    dist.assign(n, -1);
    parent.assign(n, -1);
    fore(i, n){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb(v);
        g[v].pb(u);
    }
    set<int> ciclo;
    dfs(0, -1);
    ciclo.insert(ini);
    queue<int> q;
    q.push(ini);
    dist[ini] = 0;
    for(int v = fin; v != ini; v = parent[v]){
        ciclo.insert(v);
        dist[v] = 0;
        q.push(v);
    }
    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(int v : g[u]){
            if(dist[v] == -1){
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    out(dist);
}
