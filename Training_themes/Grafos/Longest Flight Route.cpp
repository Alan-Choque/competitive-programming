/**
 * Author: Alan Choque / lounger
 * Task: Longest Flight Route
 * Date: 9/9/2026 2:04:47 PM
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
    vvi g(n);
    vi indegree(n, 0);
    vi orden;
    vi dp(n, -1e9);
    fore(i, m){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb(v);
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
        for(int v : g[u]){
            indegree[v]--;
            if(indegree[v] == 0){
                q.push(v);
            }
        }
    }
    dp[0] = 1;
    vi path;
    vi parent(n, -1);
    for(int u : orden){
        for(int v : g[u]){
            if(dp[v] < dp[u] + 1){
                dp[v] = dp[u] + 1;
                parent[v] = u;
            }
        }
    }
    for(int v = n - 1; v != -1; v = parent[v]){
        path.pb(v + 1);
    }
    reverse(all(path));
    if(dp[n - 1] == -1e9 || path[0] != 1){
        cout << "IMPOSSIBLE\n";
    }else{
        cout << SIZE(path) << endl;
        out(path);
    }

}
