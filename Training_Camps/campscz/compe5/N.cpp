/**
 * Author: Alan Choque / lounger
 * Task: N - Omg Graph
 * Date: 5/29/2026
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <cmath>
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

const ll INF = 100000000000000LL;
int raiz(int x, vi& padre){
    if(padre[x] == x) return x;
    return padre[x] = raiz(padre[x], padre);
}

void join(int a, int b, ll w, vi& padre, vi& tama, vl& mini){
    a = raiz(a, padre);
    b = raiz(b, padre);
    if(a == b) return;
    if(tama[a] > tama[b]) swap(a, b);
    padre[b] = a;
    tama[a] += tama[b];
    mini[a] = min({mini[a], mini[b], w});
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
        while(t--){
        int n, m;
        cin >> n >> m;
        vector<pair<ll, pair<int, int>>> g;
        fore(i, m){
            int u, v;
            ll w;
            cin >> u >> v >> w;
            u--; v--;
            g.pb({w, {u, v}});
        }
            sort(all(g));
            vi padre(n + 1);
            vi tama(n + 1, -1);
            vl mini(n + 1, INF);
            ll res = INF;
            for(int i = 1; i <= n; i++){
                padre[i] = i;
            }
            for(auto e : g){
                join(e.ss.ff, e.ss.ss, e.ff, padre, tama, mini);
                int a = raiz(1, padre);
                int b = raiz(n, padre);
                if(a == b){
                    res = min(res, e.ff + mini[a]);
                }
            }
            cout << res << endl;
    }
}

