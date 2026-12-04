/**
 * Author: Alan Choque / lounger
 * Task: G - Suddenly, A Tempest
 * Date: 10/16/2026 6:10:59 PM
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

struct DSU{
    vi parent, sz;
    DSU(int n){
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
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll X, Y;
    cin >> n >> X >> Y;
    vector<array<ll, 4>> v = {{0, X, 0, Y}};
    while(n--){
        char c;
        ll a, b;
        cin >> c >> a >> b;
        vector<array<ll, 4>> w;
        for(auto r : v){
            ll x1 = r[0], x2 = r[1];
            ll y1 = r[2], y2 = r[3];
            if(c == 'X'){
                if(x1 < a) w.pb({x1, min(x2, a), y1-b, y2-b});
                if(x2 > a) w.pb({max(x1, a), x2, y1+b, y2+b});
            }else{
                if(y1 < a) w.pb({x1-b, x2-b, y1, min(y2, a)});
                if(y2 > a) w.pb({x1+b, x2+b, max(y1, a), y2});
            }
        }
        v.swap(w);
    }
    int k = SIZE(v);
    DSU dsu(k);
    fore(i, k){
        for(int j = i+1; j < k; j++){
            auto a = v[i], b = v[j];
            bool ok = ((a[1] == b[0] || b[1] == a[0]) && max(a[2], b[2]) < min(a[3], b[3])) || ((a[3] == b[2] || b[3] == a[2]) && max(a[0], b[0]) < min(a[1], b[1]));
            if(ok) dsu.unite(i, j);
        }
    }
    vl area(k, 0), res;
    fore(i, k){
        int u = dsu.find(i);
        area[u] += (v[i][1]-v[i][0]) * (v[i][3]-v[i][2]);
    }
    fore(i, k){
        if(dsu.find(i) == i) res.pb(area[i]);
    }
    sort(all(res));
    cout << SIZE(res) << "\n";
    out(res);
    cout << "\n";
    return 0;
}
