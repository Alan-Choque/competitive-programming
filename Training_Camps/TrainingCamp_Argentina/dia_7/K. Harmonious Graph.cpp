/**
 * Author: Alan Choque / lounger
 * Task: K. Harmonious Graph
 * Date: 7/28/2026 1:02:09 PM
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

int n, m;
vvi adj;
vi comp;
vi mx;
int id = 0;

void dfs(int u){
    comp[u] = id;
    mx[id] = max(mx[id], u);
    for(int v : adj[u]){
        if(comp[v] == 0){
            dfs(v);
        }
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> m;
    adj.resize(n + 1);
    comp.assign(n + 1, 0);
    mx.assign(n + 1, 0);
    while(m--){
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    for(int i = 1; i <= n;i++){
        if(comp[i] == 0){
            id++;
            dfs(i);
        }
    }
    vi used(id + 1, 0);
    int res = 0;
    for(int i = 1; i <=n ;){
        int lim = mx[comp[i]];
        used[comp[i]] = 1;
        int j = i + 1;
        while(j <= lim){
            int componente = comp[j];
            if(!used[componente]){
                used[componente] = 1;
                res++;
                lim = max(lim, mx[componente]);
            } 
            j++;
        }
        i = lim + 1;
    }
    cout << res << endl;

}
