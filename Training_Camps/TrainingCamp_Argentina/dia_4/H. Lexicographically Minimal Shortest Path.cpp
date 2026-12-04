/**
 * Author: Alan Choque / lounger
 * Task: H. Lexicographically Minimal Shortest Path
 * Date: 7/23/2026 2:50:30 PM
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
    vector<vector<pair<int, char>>> g(n + 1);
    fore(i, m){
        int u, v;
        char c;
        cin >> u >> v >> c;
        g[u].pb({v, c});
        g[v].pb({u, c});
    }
    vi dist(n + 1, -1);
    queue<int> q;
    dist[n] = 0;
    q.push(n);
    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(auto [v, c] : g[u]){
            if(dist[v] == -1){
                dist[v] = dist[u] + 1;
                q.push(v);
            }
        }
    }
    vi actual ={1};
    vi padre(n + 1, - 1);
    vi usado(n + 1, 0);
    usado[1] = 1;
    string res;
    while(dist[actual[0]] > 0){
        char mejor = 'z' + 1;
        for(int u : actual){
            for(auto [v,c] : g[u]){
                if(dist[v] == dist[u] - 1){
                    mejor = min(mejor, c);
                }
            }
        }
        vi siguiente;
        for(int u : actual){
            for(auto [v, c] : g[u]){
                if(dist[v] == dist[u] - 1 && c == mejor && !usado[v]){
                    usado[v] = 1;
                    padre[v] = u;
                    siguiente.pb(v);
                }
            }
        }
        res += mejor;
        actual = siguiente;
    }
    vi camino;
    for(int u = n; u != -1; u = padre[u]){
        camino.pb(u);
    }
    reverse(all(camino));
    cout << dist[1] << endl;
    out(camino);
    cout << endl;
    cout << res << endl;
}
