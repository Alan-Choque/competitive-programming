/**
 * Author: Alan Choque / lounger
 * Task: $(PROBLEM)
 * Date: $(DATE)
 * "Code beyond limits, Road to World Finals."
 */
#include <algorithm>
#include<bits/stdc++.h>
#include <queue>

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
    int n, m, k, s, d;
    cin >> n >> m >> k >> s >> d;
    s--; d--;
    vector<vector<tuple<int, ll, int>>> g(n);
    fore(i, m){
        int u, v;
        ll w;
        cin >> u >> v >> w;
        u--; v--;
        g[u].pb({v, w, i});
        g[v].pb({u, w, i});
    }
    vector<bool> visitados(m, false);
    fore(i, k){
        vl dist(n, 4e18);
        priority_queue<pll, vll, greater<pll>> pq;
        pq.push({0, s});
        vi parent(n, -1);
        vi parentAri(n , -1);
        dist[s] =0;
        while(!pq.empty()){
            auto [d,u] = pq.top();
            pq.pop();
            if(dist[u] != d) continue;
            for(auto [v, w, id] : g[u]){
                if(visitados[id]) continue;
                if(dist[v] > dist[u] + w){
                    dist[v] = dist[u] + w;
                    parent[v] = u;
                    parentAri[v] = id;
                    pq.push({dist[v], v});
                }
            }
        }
        vi path;
        int cur = d;
        while(cur != s){
            path.pb(cur);
            int id = parentAri[cur];
            visitados[id] = true;
            cur = parent[cur];
        }
        path.pb(s);
        reverse(all(path));
        if(i == k - 1){
            cout << dist[d] << '\n';
            fore(i, SIZE(path)){
                if(i) cout << " - ";
                cout << path[i] + 1;
            }
            cout << '\n';
        }
    }
}
