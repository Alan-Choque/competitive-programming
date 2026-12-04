/**
 * Author: Alan Choque / lounger
 * Task: D. Network Editing
 * Date: 9/5/2026 5:28:22 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <new>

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
vi vis;
vi matchingVr;

bool dfs(int u){
    if(vis[u]) return false;
    vis[u] = 1;
    for(int v : g[u]){
        if(matchingVr[v] == -1 || dfs(matchingVr[v])){
            matchingVr[v] = u;
            return true;
        }
    }
    return false;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m1, m2;
    cin >> n >> m1 >> m2;
    if(m1 != m2){
        cout << -1 << endl;
        return 0;
    }
    set<pii> ini;
    set<pii> fin;
    fore(i, m1){
        int u, v;
        cin >> u >> v;
        if(u > v) swap(u, v);
        ini.insert({u, v});
    }
    fore(i, m2){
        int u, v;
        cin >>u >> v;
        if(u > v) swap(u, v);
        fin.insert({u, v});
    }
    vii sobras;
    vii faltas;
    for(auto e : ini){
        if(!fin.count(e)){
            sobras.pb(e);
        }
    }
    for(auto e : fin){
        if(!ini.count(e)){
            faltas.pb(e);
        }
    }
    int k = SIZE(sobras);
    g.assign(k, {});
    int matches = 0;
    for(int i = 0; i < k; i++){
        auto [a, b] = sobras[i];
        for(int j = 0; j < k; j++){
            auto [c, d] = faltas[j];
            if(a == c || a == d || b == c || b == d){
                g[i].pb(j);
            }
        }
    }
    matchingVr.assign(k, -1);
    fore(i, k){
        vis.assign(k, 0);
        if(dfs(i)){
            matches++;
        }
    }
    cout << 2* k - matches << endl;
}
