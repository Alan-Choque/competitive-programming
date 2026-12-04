/**
 * Author: Alan Choque / lounger
 * Task: Building Roads
 * Date: 8/12/2026 7:59:52 PM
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

map<string, vector<string>> g;
map<string, int> visited;

bool dfs(string u){
    visited[u] = 1;
    for(auto v : g[u]){
        if(visited[v] == 2) continue;
        if(visited[v] == 1){
            return true;
        }else{
            if(dfs(v)) return true;
        }
    }
    visited[u] = 2;
    return false;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
     int n, m;
     cin >> n >> m;
     fore(i, m){
        string a, b;
        cin >> a >> b;
        g[a].pb(b);
        g[b].pb(a);
     }
     for(auto [u, v] : g){
         if(visited[u] == 0){
             if(dfs(u)){
                 cout << "NO\n";
                 return 0;
             }
         }
     }
     cout << "YES\n";
     return 0;
}
