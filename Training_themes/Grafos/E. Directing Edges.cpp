/**
 * Author: Alan Choque / lounger
 * Task: E. Directing Edges
 * Date: 9/8/2026 8:52:40 PM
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

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n, m;
        cin >> n >> m;
        vvi g(n);
        queue<pii> faltantes;
        queue<int> q;
        vi orden, pos(n);
        vi indegree(n, 0);
        fore(i, m){
            int type, u, v;
            cin >> type >> u >> v;
            u--; v--;
            if(type == 1){
                g[u].pb(v);
                indegree[v]++;
            }else{
                faltantes.push({u,v});
            }
        }
        fore(i, n){
            if(indegree[i] == 0) q.push(i);
        }
        int procesados = 0;
        while(!q.empty()){
            int u = q.front();
            q.pop();
            procesados++;
            orden.pb(u);
            for(int v : g[u]){
                indegree[v]--;
                if(indegree[v] == 0){
                    q.push(v);
                }
            }
        }
        if(procesados != n){
            cout << "NO\n";
            continue;
        }
        fore(i, n){
            pos[orden[i]] = i;
        }
        while(!faltantes.empty()){
            auto [u, v] = faltantes.front();
            faltantes.pop();
            if(pos[u] < pos[v]){
                g[u].pb(v);
            }else{
                g[v].pb(u);
            }
        }
        cout << "YES\n";
        for(int u = 0; u < n; u++){
            for(int v : g[u]){
                cout << u + 1 << " " << v + 1 << endl;
            }
        }
    }
    return 0;
}
