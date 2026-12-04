/**
 * Author: Alan Choque / lounger
 * Task: 1242. Werewolf
 * Date: 10/28/2026 11:49:01 AM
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

vi descendientes, ancestros;
vvi g, rg;
void dfs(int u){
    descendientes[u] = true;
    for(int v : g[u]){
        if(!descendientes[v]){
            dfs(v);
        }
    }
}

void dfs2(int u){
    ancestros[u] = true;
    for(int v: rg[u]){
        if(!ancestros[v]){
            dfs2(v);
        }
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    ancestros.assign(n, false);
    descendientes.assign(n, false);
    g.resize(n);
    rg.resize(n);
    string s;
    while(cin >> s && s != "BLOOD"){
        int u = stoi(s), v;
        cin >> v;
        u--; v--;
        g[u].pb(v);
        rg[v].pb(u);
    }
    int u;
    while(cin >> u){
        u--;
        dfs(u);
        dfs2(u);
    }
    bool ok = false;
    fore(i, n){
        if(!ancestros[i] && !descendientes[i]){
            cout << i + 1 << " ";
            ok = 1;
        }
    }
    if(!ok){
        cout << 0;
    }
    cout << '\n';
    
}
