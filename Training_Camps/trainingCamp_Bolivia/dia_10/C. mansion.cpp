/**
 * Author: Alan Choque / lounger
 * Task: C. mansion
 * Date: 7/17/2026 2:25:56 PM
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
    fore(i, m){
        int u, v, w;
        cin >> u >> v >> w;
        u--; v--;
        g[u].pb({v, w});
    }
    const int INF = 1e9;
    vi dist(n, INF);
    deque<int> q;
    dist[0] = 0;
    q.push_front(0);
    while(!q.empty()){
        int u  = q.front();
        q.pop_front();
        for(auto [v, w] : g[u]){
            if(dist[v] > dist[u] + w){
                dist[v] = dist[u] + w;
                if(w == 0){
                    q.push_front(v);
                }else{
                    q.push_back(v);
                }
            }
        }
    }
    if(dist[n - 1] == INF){
        cout << -1 << endl;
    }else{
        cout << dist[n - 1] << endl;
    }
}
