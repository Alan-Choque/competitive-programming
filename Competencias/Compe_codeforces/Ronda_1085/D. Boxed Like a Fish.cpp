/**
 * Author: Alan Choque / zoryn
 * Task: D. Boxed Like a Fish
 * Date: 3/8/2026 12:39:38 PM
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
#define in for(auto &i : v) cin >> i;
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int test;
    cin >> test;
    while(test--){
        int n, k, inicio;
        cin >> n >> k >> inicio;
        vector<vii> adj(n + 1);
        vi t(2*n), h(2 * n);
        fore(i, n - 1){
            int u, v;
            cin >> u >> v;
            int ef = 2 * i;
            int eb = 2 * i + 1;
            adj[u].pb({v, ef});
            adj[v].pb({u, eb});
            t[ef] = u;
            h[ef] = v;
            t[eb] = v;
            h[eb] = u;
        }
        vi deg(n + 1, 0);
        vector<bool> bueno(n + 1, false);
        vi degB(n + 1, 0);
        vi D(2 * n, 1e9);
        vector<bool> contr(2 * n, false);
        for(int i = 1; i <= n ;i++){
            deg[i] = adj[i].size();
        }
        vvi Q(k + 2);
        int act = 1;
        auto pushE = [&](int e, int d){
            if(d <= k && d < D[e]){
                D[e] = d;
                Q[d].pb(e);
                act = min(act, d);
            }
        };
        for(int i = 1; i <= n ; i++){
            if(deg[i] == 1){
                bueno[i] = true;
                int eo = adj[i][0].ss;
                int ei = eo ^ 1;
                pushE(ei, 1);
            }
        }
        while(act <= k){
            if(Q[act].empty()){
                act++;
                continue;
            }
            int e = Q[act].back();
            Q[act].pop_back();
            int d = act;
            if(d > D[e]) continue;
            int u = t[e];
            int v = h[e];
            if(d < k){
                degB[u]++;
                if(degB[u] == 2 && !bueno[u]){
                    bueno[u] = true;
                    for(auto& edge : adj[u]){
                        int ei = edge.ss ^ 1;
                        pushE(ei, 1);
                    }
                }
            }
            if(d + 1 <= k){
                for(auto& edge : adj[u]){
                    int sig = edge.ff;
                    if(sig == v) continue;
                    int eiy = edge.ss ^ 1;
                    pushE(eiy, d + 1);
                }
            }
        }
        int caminos = 0;
        for(auto& edge : adj[inicio]){
            if(D[edge.ss] <= k) caminos++;
        }
        if(caminos >= 2){
            cout << "YES\n";
        }else{
            cout << "NO\n";
        }
    }
    return 0;
}
