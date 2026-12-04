/**
 * Author: Alan Choque / lounger
 * Task: A. Party
 * Date: 9/17/2026 12:30:00 AM
 * "Code beyond limits, Road to World Finals."
 */
#include <algorithm>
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
vi depth;
void dfs(int u, int p){
    for(int v : g[u]){
        if(v == p) continue;
        depth[v] = depth[u] + 1;
        dfs(v, u);
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n;
    g.resize(n);
    depth.assign(n, -1);
    vi raices;
    fore(i, n){
        int p;
        cin >> p;
        if(p == -1){
            raices.pb(i);
        }else{
            p--;
            g[p].pb(i);
        }
    }
    for(int x : raices){
        depth[x] = 1;
        dfs(x, -1);
    }
    cout << *max_element(all(depth)) << endl;
}
