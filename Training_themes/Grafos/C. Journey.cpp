/**
 * Author: Alan Choque / lounger
 * Task: C. Journey
 * Date: 9/12/2026 8:18:24 PM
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
    int n, m, T;
    cin >> n >> m >> T;
    vector<vii> g(n);
    vi orden;
    vi indegree(n, 0);
    fore(i, m){
        int u, v, t;
        cin >> u >> v >> t;
        u--; v--;
        g[u].pb({v, t});
        indegree[v]++;
    }
    queue<int> q;
    fore(i, n){
        if(indegree[i] == 0){
            q.push(i);  
        }
    }
    while(!q.empty()){
        int u = q.front();
        q.pop();
        orden.pb(u);
        for(auto [v,w] : g[u]){
            indegree[v]--;
            if(indegree[v] == 0){
                q.push(v);
            }
        }
    }
    int INF = T + 1;
    vvi dp(n, vi(n + 1, INF));
    vvi parent(n, vi(n + 1, -1));
    dp[0][1] = 0;
    for(int u : orden){
        for(int k = 1; k < n; k++){
            if(dp[u][k] > T) continue;
            for(auto [v, w] : g[u]){
                ll newt = (ll)dp[u][k] + w;
                if(newt <= T && newt < dp[v][k + 1]){
                    dp[v][k + 1] = newt;
                    parent[v][k + 1] = u;
                }
            }
        }
    }
    int mejorK = 0;
    for(int k = 1; k <= n; k++){
        if(dp[n - 1][k] <= T){
            mejorK = k;
        }
    }
    vi path;
    int v = n - 1;
    int k = mejorK;
    while(k > 0){
        path.pb(v);
        if(k == 1) break;
        v = parent[v][k];
        k--;

    }
    reverse(all(path));
    cout << mejorK << endl;
    out(path);
    return 0;
}
