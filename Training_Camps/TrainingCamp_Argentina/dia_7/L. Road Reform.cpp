/**
 * Author: Alan Choque / lounger
 * Task: L. Road Reform
 * Date: 7/28/2026 2:16:27 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <cinttypes>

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
    vi p, tam;
    DSU(int n){
        p.resize(n + 1);
        tam.assign(n + 1, 1);
        iota(all(p), 0);
    }
    int find(int x){
        if(p[x] == x) return x;
        return p[x] = find(p[x]);
    }

    bool unite(int a, int b){
        a = find(a);
        b = find(b);
        if(a == b) return false;
        if(tam[a] < tam[b]) swap(a, b);
        p[b] = a;
        tam[a] += tam[b];
        return true;
    }
};

struct Arista{
    int u, v;
    ll w;
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n, m;
        ll k;
        cin >> n >> m>> k;
        vector<Arista> ed(m);
        ll cerca = (ll)4e18;
        fore(i, m){
            cin >> ed[i].u >> ed[i].v >> ed[i].w;
            cerca = min(cerca, abs(ed[i].w - k));
        }
        sort(all(ed), [](Arista a, Arista b){
                return a.w < b.w;
                });
        DSU dsu(n);
        ll res = 0;
        int used = 0;
        for(auto [u, v, w] : ed){
            if(dsu.unite(u,v)){
                res += max(0LL, w - k);
                used++;
                if(used == n - 1) break;
            }
        }
        if(res == 0){
            cout << cerca << endl;
        }else{
            cout << res << endl;
        }
    }
}
