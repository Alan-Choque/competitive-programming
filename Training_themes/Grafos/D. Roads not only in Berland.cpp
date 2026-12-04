/**
 * Author: Alan Choque / lounger
 * Task: D. Roads not only in Berland
 * Date: 9/18/2026 9:19:49 PM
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
vi parent;
vi sz;

void init(int n){
    parent.resize(n);
    sz.assign(n, 1);
    iota(all(parent), 0);
}

int find(int u){
    if(parent[u] == u) return u;
    return parent[u] = find(parent[u]);
}

void unite(int u, int v){
    u = find(u);
    v = find(v);
    if(u == v) return;
    if(sz[u] < sz[v]) swap(u, v);
    parent[v] = u;
    sz[u] += sz[v];
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n;
    init(n);
    vii sobrantes;
    fore(i, n - 1){
        int u, v;
        cin >> u >> v;
        u--; v--;
        if(find(u) == find(v)){
            sobrantes.pb({u, v});
        }else{
            unite(u, v);
        }
    }
    vi roots;
    fore(i, n){
        if(find(i) == i){
            roots.pb(i);
        }
    }
    cout << SIZE(sobrantes) << endl;
    for(int i = 1; i < SIZE(roots); i++){
        auto [u, v] = sobrantes[i - 1];
        cout << u + 1 << " " << v + 1 << " " << roots[0] + 1 << " " << roots[i] + 1 << endl;
    }
}
