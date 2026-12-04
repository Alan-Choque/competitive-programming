/**
 * Author: Alan Choque / lounger
 * Task: D. Almost Acyclic Graph
 * Date: 8/17/2026 6:23:11 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <cmath>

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

int n, m;
vi state;
vector<vii> g;
vi parentNodo;
vi parentEdge;
vi ciclos;

bool dfs(int u){
    state[u] = 1;
    for(auto [v, id] : g[u]){
        if(state[v] == 0){
            parentNodo[v] = u;
            parentEdge[v] = id;
            if(dfs(v)) return true;
        }else if(state[v] == 1){
            ciclos.pb(id);
            int cur = u;
            while(cur != v){
                ciclos.pb(parentEdge[cur]);
                cur = parentNodo[cur];
            }
            return true;
        }
    }
    state[u] = 2;
    return false;
}

bool dfs2(int u, int bannedEdge){
    state[u] = 1;
    for(auto [v, id] : g[u]){
        if(id == bannedEdge) continue;
        if(state[v] == 1) return true;
        if(state[v] == 0){
            if(dfs2(v, bannedEdge)){
                return true;
            }
        }
    }
    state[u] = 2;
    return false;
}

bool oki(int bannedEdge){
    state.assign(n, 0);
    fore(i, n){
        if(state[i] == 0){
            if(dfs2(i, bannedEdge)){
                return true;
            }
        }
    }
    return false;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> m;
    g.resize(n);
    parentNodo.assign(n, -1);
    parentEdge.assign(n, -1);
    fore(i, m){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb({v, i});
    }
    state.assign(n, 0);
    bool ok = false;
    fore(i, n){
        if(state[i] == 0){
            if(dfs(i)){
                ok = true;
                break;
            }
        }
    }
    if(!ok){
        cout << "YES\n";
        return 0;
    }
    for(int edgeid : ciclos){
        if(!oki(edgeid)){
            cout << "YES\n";
            return 0;
        }
    }
    cout << "NO\n";
}
