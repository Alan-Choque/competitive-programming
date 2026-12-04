/**
 * Author: Alan Choque / lounger
 * Task: K. Quantum Stones
 * Date: 7/14/2026 5:07:23 PM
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
using estado = tuple<ll, int, int>;

const ll INF = (1LL << 62);

struct Nodo{
    int to;
    ll normal;
    ll modificado;
};

ll costo(int w){
    int x = w;
    ll res = INF;
    for(int p = 2; p * p <= x; p++){
        if(x % p != 0) continue;
        res = min(res, 1LL * w / p + 2LL * p);
        while(x % p == 0){
            x /= p;
        }
    }
    if(x > 1){
        res = min(res, 1LL * w /x + 2LL * x);
    }
    return res;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n, m, k;
        cin >> n >> m >> k;
        vector<vector<Nodo>> g(n + 1);
        fore(i, m){
            int u, v, w;
            cin >> u >> v >> w;
            ll modi = costo(w);
            g[u].pb({v, w, modi});
            g[v].pb({u, w, modi});
        }
        int S, E;
        cin >> S >> E;
        vvl distancia(n + 1, vl(k + 1, INF));
        priority_queue<estado, vector<estado>, greater<estado>> pq;
        distancia[S][0] = 0;
        pq.push({0, S, 0});
        while(!pq.empty()){
            auto [actualDis, u, usado] = pq.top();
            pq.pop();
            if(actualDis != distancia[u][usado]) continue;
            for(const Nodo &nodo : g[u]){
                int v = nodo.to;
                ll nuevaDist = actualDis + nodo.normal;
                if(nuevaDist < distancia[v][usado]){
                    distancia[v][usado] = nuevaDist;
                    pq.push({nuevaDist, v, usado});
                }
                if(usado < k && nodo.modificado != INF){
                    nuevaDist = actualDis + nodo.modificado;
                    if(nuevaDist < distancia[v][usado + 1]){
                        distancia[v][usado + 1] = nuevaDist;
                        pq.push({nuevaDist, v, usado + 1});
                    }
                }
            }
        }
        ll res = INF;
        for(int usado = 0; usado <= k; usado++){
            res = min(res, distancia[E][usado]);
        }
        cout << (res == INF ? -1 : res) << endl;
    }
}
