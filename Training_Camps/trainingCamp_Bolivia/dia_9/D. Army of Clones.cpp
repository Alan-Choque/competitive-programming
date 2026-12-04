/**
 * Author: Alan Choque / lounger
 * Task: D. Army of Clones
 * Date: 7/16/2026 3:01:23 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <queue>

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

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    vvl g(n);
    fore(i, m){
        int u, v;
        cin >> u >> v;
        u--, v--;
        g[u].pb(v);
        g[v].pb(u);
    }
    ll x;
    cin >> x;
    vl a(n);
    in(a);
    vl mejor(n, - 1);
    priority_queue<pll> pq;
    if(x <= a[0]){
        x /= 2;
    }
    if(x == 0){
        cout << 0 << endl;
        return 0;
    }
    mejor[0] = x;
    pq.push({x, 0});
    while(!pq.empty()){
        auto [clon, u] = pq.top();
        pq.pop();
        if(clon != mejor[u]){
            continue;
        }
        for(int v : g[u]){
            ll sig = clon;
            if(sig <= a[v]){
                sig /= 2;
            }
            if(sig > mejor[v]){
                mejor[v] = sig;
                pq.push({sig, v});
            }
        }
    }
    cout << max(0LL, mejor[n - 1]) << endl;
}
