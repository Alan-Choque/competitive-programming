/**
 * Author: Alan Choque / lounger
 * Task: A. Learning Languages
 * Date: 9/18/2026 9:07:16 PM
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
vi parent;
vi sz;

void init(int n, int m){
    parent.resize(n + m);
    sz.assign(n + m, 1);
    fore(i, n + m){
        parent[i] = i;
    }
}

int find(int u){
    if(parent[u] == u) return u;
    return parent[u] = find(parent[u]);
}

void unite(int u, int v){
    u = find(u);
    v = find(v);
    if(u == v) return;
    if(sz[u] < sz[v]){
        swap(u, v);
    }
    parent[v] = u;
    sz[u] += sz[v];
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> m;
    init(n, m);
    bool ok = false;
    fore(i, n){
        int k;
        cin >> k;
        if(k > 0) ok = true;
        while(k--){
            int l;
            cin >> l;
            l--;
            unite(i, n + l);
        }
    }
    if(!ok){
        cout << n << endl;
        return 0;
    }
    set<int> componentes;
    fore(i, n){
        componentes.insert(find(i));
    }
    cout << SIZE(componentes) - 1 << endl;
}
