/**
 * Author: Alan Choque / lounger
 * Task: D. Two Paths
 * Date: 9/17/2026 11:41:06 AM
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
pii bfs(int s, int banU, int banV){
    vi dist(n, -1);
    dist[s] = 0;
    queue<int> q;
    q.push(s);
    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(int v : g[u]){
            if((u == banU & v == banV) || (v == banU && u == banV)) continue;
            if(dist[v] == -1){
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    int maxnode = s, maxDist = 0;
    fore(i, n){
        if(dist[i] > maxDist){
            maxDist = dist[i];
            maxnode = i;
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
    int res = 0;
    fore(u, n){
        for(int v : g[u]){
            auto[x, di] = bfs(u, u, v);
            auto[y, dia] = bfs(x, u, v);
            auto[x2, d2] = bfs(v, u, v);
            auto[y2, dib] = bfs(x2, u, v);
            res = max(res, dia * dib);
        }
    }
    cout << res << endl;
}
