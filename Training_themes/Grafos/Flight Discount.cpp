/**
 * Author: Alan Choque / lounger
 * Task: Flight Discount
 * Date: 8/12/2026 9:58:28 AM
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

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    vector<vii> g(n);
    vector<vii> rg(n);
    vector<array<int, 3>> edges;
    fore(i, m){
        int u, v, w;
        cin >> u >> v >> w;
        u--; v--;
        g[u].pb({v, w});
        rg[v].pb({u, w});
        edges.pb({u, v, w});
    }
    priority_queue<pll, vll, greater<pll>> q;
    vl dist(n, 1e18);
    dist[0] = 0;
    q.push({0, 0});
    while(!q.empty()){
        auto [d, u] = q.top();
        q.pop();
        if(d != dist[u]) continue;
        for(auto [v, w] : g[u]){
            if(dist[v] > dist[u] + w){
                dist[v] = dist[u] + w;
                q.push({dist[v], v});
            }
        }
    }
    vl dist2(n, 1e18);
    dist2[n -1] = 0;
    q.push({0, n - 1});
    while(!q.empty()){
        auto [d, u] = q.top();
        q.pop();
        if(d != dist2[u]) continue;
        for(auto [v, w] : rg[u]){
            if(dist2[v] > dist2[u] + w){
                dist2[v] = dist2[u] + w;
                q.push({dist2[v], v});
            }
        }
    }
    ll res = 1e18;
    for(auto [u, v, w] : edges){
        res = min(res, dist[u] + w / 2 + dist2[v]);
    }
    cout << res << endl;
}
