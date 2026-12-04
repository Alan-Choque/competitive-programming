/**
 * Author: Alan Choque / lounger
 * Task: A. A Colorful Tree
 * Date: 7/8/2026 4:21:58 PM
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

vvi g;
vi color, res;
unordered_map<int, int> cnt;
int dis = 0;

void dfs(int u, int p){
    if(cnt[color[u]] == 0){
        dis++;
    }
    cnt[color[u]]++;
    res[u] = dis;
    for(int v : g[u]){
        if(v != p){
            dfs(v, u);
        }
    }
    cnt[color[u]]--;
    if(cnt[color[u]] == 0){
        dis--;
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, q;
    cin >> n >> q;
    color.resize(n + 1);
    res.resize(n + 1);
    g.resize(n + 1);
    for(int i = 1; i <= n; i++){
        cin >> color[i];
    }
    fore(i, n - 1){
        int u, v;
        cin >> u >> v;
        g[u].pb(v);
        g[v].pb(u);
    }
    dfs(1, 0);
    while(q--){
        int x;
        cin >> x;
        cout << res[x] << endl;
    }
}

