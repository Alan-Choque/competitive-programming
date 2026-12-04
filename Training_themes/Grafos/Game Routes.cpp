/**
 * Author: Alan Choque / lounger
 * Task: Game Routes
 * Date: 9/11/2026 9:58:46 AM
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

const int MOD = 1e9 + 7;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    vvi g(n);
    vi indegree(n, 0);
    fore(i,m){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb(v);
        indegree[v]++;
    }
    vi orden;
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
    vi dp(n, 0);
    dp[0] = 1;
    for(int u : orden){
        if(dp[u] == 0) continue;
        for(int v : g[u]){
            dp[v] = (dp[v] + dp[u]) % MOD;
        }
    }
    cout << dp[n - 1] << endl;

}
