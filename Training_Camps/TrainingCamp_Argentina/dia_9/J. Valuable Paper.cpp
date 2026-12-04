/**
 * Author: Alan Choque / lounger
 * Task: J. Valuable Paper
 * Date: 7/30/2026 2:33:51 PM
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

const int INF = 1e9 + 7;
struct Edge{
    int u, v, d;
};

struct HopcroftKarp{
    int n;
    vi paru, parv, dist;
    vvi adj;
    HopcroftKarp(int n) : n(n), paru(n + 1, 0), parv(n + 1, 0), dist(n + 1, 0), adj(n + 1){}
    void addegde(int u, int v){
        adj[u].pb(v);
    }
    bool bfs(){
        queue<int> q;
        for(int u = 1; u <= n; u++){
            if(paru[u] == 0){
                dist[u] = 0;
                q.push(u);
            }else{
                dist[u] = INF;
            }
        }
        dist[0] = INF;
        while(!q.empty()){
            int u = q.front();
            q.pop();
            if(dist[u] < dist[0]){
                for(int v : adj[u]){
                    if(dist[parv[v]] == INF){
                        dist[parv[v]] = dist[u] + 1;
                        q.push(parv[v]);
                    }
                }
            }
        }
        return dist[0] != INF;
    }
    bool dfs(int u){
        if(u != 0){
            for(int v : adj[u]){
                if(dist[parv[v]] == dist[u] + 1){
                    if(dfs(parv[v])){
                        parv[v] = u;
                        paru[u] = v;
                        return true;
                    }
                }
            }
            dist[u] = INF;
            return false;
        }
        return true;
    }
    int maxmatching(){
        int matching = 0;
        while(bfs()){
            for(int u = 1; u <= n; u++){
                if(paru[u] == 0 && dfs(u)){
                    matching++;
                }
            }
        }
        return matching;
    }
};

bool check(int n, vector<Edge>& edges, int maxd){
    HopcroftKarp hk(n);
    for(auto& edge : edges){
        if(edge.d <= maxd){
            hk.addegde(edge.u, edge.v);
        }
    }
    return hk.maxmatching() == n;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >>  n>> m;
    vector<Edge> edges(m);
    int lo = INF, hi = 0;
    fore(i, m){
        cin >> edges[i].u >> edges[i].v >> edges[i].d;
        hi = max(hi, edges[i].d);
        lo = min(lo, edges[i].d);
    }
    int res = -1;
    while(lo <= hi){
        int mid = lo + ((hi - lo) >> 1);
        if(check(n, edges, mid)){
            res = mid;
            hi = mid - 1;
        }else{
            lo = mid + 1;
        }
    }
    cout << res << endl;
}
