/**
 * Author: Alan Choque / lounger
 * Task: Subordinates
 * Date: 9/16/2026 11:58:36 PM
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

int n;
vvi g;
vi sub;
void dfs(int u, int p){
    sub[u] = 1;
    for(int v : g[u]){
        if(v == p) continue;
        dfs(v, u);
        sub[u] += sub[v];
    }
}


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n;
    g.resize(n);
    sub.resize(n, 0);
    for(int i = 1;  i < n; i++){
        int x;
        cin >> x;
        x--;
        g[i].pb(x);
        g[x].pb(i);
    }
    dfs(0, -1);
    fore(i, n){
        sub[i]--;
    }
    out(sub);
}
