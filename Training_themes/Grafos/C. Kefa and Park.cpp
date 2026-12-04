/**
 * Author: Alan Choque / lounger
 * Task: C. Kefa and Park
 * Date: 9/17/2026 1:40:50 AM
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
vvi g;
vi a;
int res = 0;
void dfs(int u, int p, int estado){
    if(estado > m) return;
    bool hoja = true;
    for(int v : g[u]){
        if(v == p) continue;
        hoja = false;
        dfs(v, u, (a[v] ? estado + 1 : 0));
    }
    if(hoja) res++;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> m;
    g.resize(n);
    a.resize(n);
    in(a);
    fore(i, n - 1){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb(v);
        g[v].pb(u);
    }
    dfs(0, -1, (a[0] ? 1 : 0));
    cout << res << endl;
}
