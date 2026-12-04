/**
 * Author: Alan Choque / lounger
 * Task: Tree Diameter
 * Date: 9/17/2026 9:44:45 AM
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
int maxDist = 0;
int farthest = 0;
void dfs(int u, int p, int d){
    if(d > maxDist){
        maxDist = d;
        farthest = u;
    }
    for(int v : g[u]){
        if(v == p) continue;
        dfs(v, u, d + 1);
    }
}

pair<int, int> bfs(int s){
    vi dist(n, -1);
    dist[s] = 0;
    queue<int> q;
    q.push(s);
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
    int maxnode = 0, maxDist = 0;
    fore(i, n){
        if(dist[i] > maxDist){
            maxnode = i;
            maxDist = dist[i];
        }
    }
    return {maxnode, maxDist};
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n;
    g.resize(n);
    fore(i, n - 1){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb(v);
        g[v].pb(u);
    }
    dfs(0, -1, 0);
    dfs(farthest, -1, 0);
    auto [u, dist] = bfs(0);
    auto [v, diametro] = bfs(u);
    cout << diametro << endl;
}
