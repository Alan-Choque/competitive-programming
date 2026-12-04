/**
 * Author: Alan Choque / lounger
 * Task: C. A and B and Lecture Rooms
 * Date: 7/24/2026 4:56:37 PM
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

const int MAXN = 100005;
const int LOG = 18;

vi g[MAXN];
int up[MAXN][LOG];
int dep[MAXN];
int tam[MAXN];

void dfs(int u, int p){
    up[u][0]= p;
    tam[u] = 1;
    for(int i = 1; i < LOG; i++){
        up[u][i] = up[up[u][i - 1]][i -1];
    }
    for(int v : g[u]){
        if(v == p) continue;
        dep[v] = dep[u] + 1;
        dfs(v, u);
        tam[u] += tam[v];
    }
}

int subir(int u, int k){
    fore(i, LOG){
        if(k & (1 << i)){
            u = up[u][i];
        }
    }
    return u;
}

int lca(int u, int v){
    if(dep[u] < dep[v]) swap(u, v);
    u = subir(u, dep[u] - dep[v]);
    if(u == v){
        return u;
    }
    for(int i = LOG - 1; i >= 0; i--){
        if(up[u][i] != up[v][i]){
            u = up[u][i];
            v = up[v][i];
        }
    }
    return up[u][0];
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    fore(i, n - 1){
        int u, v;
        cin >> u >> v;
        g[u].pb(v);
        g[v].pb(u);
    }
    dfs(1, 1);
    int q;
    cin >> q;
    while(q--){
        int x, y;
        cin >> x >> y;
        if(x == y){
            cout << n << endl;
            continue;
        }
        int z = lca(x, y);
        int d = dep[x] + dep[y] - 2 * dep[z];
        if(d % 2){
            cout << 0 << endl;
            continue;
        }
        if(dep[x] == dep[y]){
            int a = subir(x, d / 2- 1);
            int b= subir(y, d / 2 - 1);
            cout << n - tam[a] - tam[b] << endl;
        }else{
            if(dep[x] < dep[y]){
                swap(x, y);
            }
            int a = subir(x, d / 2);
            int b = subir(x, d / 2 - 1);
            cout << tam[a] - tam[b] << endl;
        }
    }
}
