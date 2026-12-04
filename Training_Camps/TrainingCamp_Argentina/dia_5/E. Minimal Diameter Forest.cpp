/**
 * Author: Alan Choque / lounger
 * Task: E. Minimal Diameter Forest
 * Date: 7/24/2026 3:01:21 PM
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
    if(m == 0 && n == 2){
        cout << 1 << endl;
        cout << "1 2\n";
        return 0;
    }
    vvi g(n + 1);
    fore(i, m){
        int u, v;
        cin >> u >> v;
        g[u].pb(v);
        g[v].pb(u);
    }
    vii comp;
    vi vis(n + 1);
    for(int i = 1; i <= n; i++){
        if(vis[i]) continue;
        queue<int> q;
        vi dist(n + 1, -1), padre(n + 1, - 1);
        q.push(i);
        vis[i] = 1;
        dist[i] = 0;
        int a = i;
        while(!q.empty()){
            int u = q.front();
            q.pop();
            if(dist[u] > dist[a]) a = u;
            for(int v : g[u]){
                if(dist[v] == -1){
                    dist[v] = dist[u] + 1;
                    vis[v] = 1;
                    q.push(v);
                }
            }
        }
        fill(all(dist), -1);
        q.push(a);
        dist[a] = 0;
        int b = a;
        while(!q.empty()){
            int u = q.front();
            q.pop();
            if(dist[u] > dist[b]) b = u;
            for(int v : g[u]){
                if(dist[v] == -1){
                    dist[v] = dist[u] + 1;
                    padre[v] = u;
                    q.push(v);
                }
            }
        }
        vi camino;
        for(int u = b; u != -1; u = padre[u]){
            camino.pb(u);
        }
        comp.pb({dist[b], camino[SIZE(camino) /2]});
    }
    sort(rall(comp));
    vii res;
    int prin = comp[0].ss;
    for(int i = 1; i < SIZE(comp); i++){
        int centro = comp[i].ss;
        res.pb({prin, centro});
        g[prin].pb(centro);
        g[centro].pb(prin);
    }
    queue<int> q;
    vi dist(n + 1, -1);
    q.push(1);
    dist[1] = 0;
    int a = 1;
    while(!q.empty()){
        int u = q.front();
        q.pop();
        if(dist[u] > dist[a]) a = u;
        for(int v : g[u]){
            if(dist[v] == -1){
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    fill(all(dist), - 1);
    q.push(a);
    dist[a] = 0;
    int b = a;
    while(!q.empty()){
        int u = q.front();
        q.pop();
        if(dist[u] > dist[b]) b = u;
        for(int v : g[u]){
            if(dist[v] == -1){
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    cout << dist[b] << endl;
    for(auto [u, v] : res){
        cout << u << " " << v << endl; 
    }

}
