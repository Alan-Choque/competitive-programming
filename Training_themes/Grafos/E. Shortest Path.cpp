/**
 * Author: Alan Choque / lounger
 * Task: E. Shortest Path
 * Date: 9/16/2026 11:25:30 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <climits>
#include <cmath>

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
#define out(v) for(auto &i : v) cout << i + 1 << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  
#define SIZE(v) (int)v.size()

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m, k;
    cin >> n >> m >> k;
    vvi g(n);
    fore(i, m){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb(v);
        g[v].pb(u);
    }
    set<tuple<int, int, int>> bad;
    fore(i, k){
        int a, b, c;
        cin >> a >> b >> c;
        a--; b--; c--;
        bad.insert({a,b,c});
    }
    vvi dist(n, vi(n, - 1));
    vvi parent(n, vi(n, -1));
    queue<pii> q;
    for(int v : g[0]){
        dist[0][v] = 1;
        parent[0][v] = -1;
        q.push({0, v});
    }
    while(!q.empty()){
        auto [prev, u] = q.front();
        q.pop();
        for(int v : g[u]){
            if(bad.count({prev, u, v})) continue;
            if(dist[u][v] == -1){
                dist[u][v] = dist[prev][u] + 1;
                parent[u][v] = prev;
                q.push({u, v});
            }
        }
    }
    int bestPrev = -1;
    int bestDist = INT_MAX;
    fore(prev, n){
        if(dist[prev][n-1] != -1 && dist[prev][n -1] < bestDist){
            bestDist = dist[prev][n -1];
            bestPrev = prev;
        }
    }
    if(bestPrev == -1){
        cout << -1 << endl;
        return 0;
    }
    vi path;
    int u = n - 1;
    int prev = bestPrev;
    path.pb(u);
    while(true){
        path.pb(prev);
        int pp = parent[prev][u];
        if(pp ==-1){
            break;
        }
        u = prev;
        prev = pp;
    }
    reverse(all(path));
    cout << bestDist << endl;
    out(path);

}
