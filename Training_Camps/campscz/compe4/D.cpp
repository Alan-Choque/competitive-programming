/**
 * Author: Alan Choque / lounger
 * Task: D - Game Routes
 * Date: 5/28/2026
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
    vi degree(n, 0);
    fore(i, m){
        int a, b;
        cin >> a >> b;
        a--;
        b--;
        g[a].pb(b);
        degree[b]++;
    }
    queue<int> q;
    fore(i, n){
        if(degree[i] == 0) q.push(i);
    }
    vl dp(n, 0);
    dp[0] = 1;
    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(auto v : g[u]){
            dp[v] = (dp[v] + dp[u]) % MOD;
            degree[v]--;
            if(degree[v] == 0){
                q.push(v);
            }
        }
    }
    cout << dp[n - 1] << '\n';
    return 0;
}

