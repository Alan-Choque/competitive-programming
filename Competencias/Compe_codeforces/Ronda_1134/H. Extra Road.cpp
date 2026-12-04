/**
 * Author: Alan Choque / lounger
 * Task: H. Extra Road
 * Date: 11/12/2026 12:32:34 PM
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
vi tam;
int res;

void dfs(int u, int p){
    tam[u] = 1;
    vi hijos;
    for(int v : g[u]){
        if(v == p) continue;
        dfs(v, u);
        tam[u] += tam[v];
        hijos.pb(tam[v]);
    }
    sort(rall(hijos));
    if(u == 0 && SIZE(hijos) >= 3){
        res = max(res, hijos[2]);
    }
    if(u != 0 && SIZE(hijos) >= 2){
        res = max(res, hijos[1]);
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        g.assign(n, vi());
        tam.assign(n, 0);
        res = 0;
        fore(i, n - 1){
            int u, v;
            cin >> u >> v;
            u--; v--;
            g[u].pb(v);
            g[v].pb(u);
        }
        dfs(0, 0);
        cout << n - res << endl;
    }
}
