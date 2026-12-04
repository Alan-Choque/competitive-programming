/**
 * Author: Alan Choque / lounger
 * Task: C. Dijkstra?
 * Date: 8/12/2026 9:42:32 AM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <mutex>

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

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    vector<vii> g(n);
    fore(i, m){
        int u, v, w;
        cin >> u >> v >> w;
        u--; v--;
        g[u].pb({v, w});
        g[v].pb({u, w});
    }
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> q;
    vl dist(n, 1e9);
    dist[0] = 0;
    q.push({0, 0});
    vi parent(n, -1);
    while(!q.empty()){
        auto [d, u] = q.top();
        q.pop();
        if(d != dist[u]) continue;
        for(auto [v, w] : g[u]){
            if(dist[v] > dist[u] + w){
                dist[v] = dist[u] + w;
                parent[v] = u;
                q.push({dist[v], v});
            }
        }
    }
    if(dist[n -1] == 1e9){
        cout << -1 << endl;
        return 0;
    }
    vi path;
    for(int v = n - 1; v != 0; v = parent[v]){
        path.pb(v + 1);
    }
    path.pb(1);
    reverse(all(path));
    out(path);
}
