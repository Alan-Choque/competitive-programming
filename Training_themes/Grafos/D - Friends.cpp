/**
 * Author: Alan Choque / lounger
 * Task: D - Friends
 * Date: 9/18/2026 4:47:52 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <numeric>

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
int maxsize;

void init(int n){
    parent.resize(n);
    iota(all(parent), 0);
    sz.assign(n, 1);
    maxsize = 1;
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
    maxsize = max(sz[u], maxsize);
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> m;
    init(n);
    fore(i, m){
        int u, v;
        cin >> u >> v;
        u--; v--;
        unite(u, v);
    }
    cout << maxsize << endl;
}
