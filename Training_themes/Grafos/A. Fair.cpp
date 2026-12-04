/**
 * Author: Alan Choque / lounger
 * Task: A. Fair
 * Date: 9/13/2026 11:43:57 PM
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
    int n, m, k, s;
    cin >> n >> m >> k >> s;
    vi tipos(n);
    vvi fuentes(n);
    fore(i, n){
        cin >> tipos[i];
        tipos[i]--;
        fuentes[tipos[i]].pb(i);
    }
    vvi g(n);
    fore(i, m){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb(v);
        g[v].pb(u);
    }
    vvi dist(n, vi(k, -1));
    fore(tipo, k){
        queue<int> q;
        for(int nodo : fuentes[tipo]){
            q.push(nodo);
            dist[nodo][tipo] = 0;
        }
        while(!q.empty()){
            int u = q.front();
            q.pop();
            for(int v : g[u]){
                if(dist[v][tipo] == -1){
                    dist[v][tipo] = dist[u][tipo] + 1;
                    q.push(v);
                }
            }
        }
    }
    fore(i, n){
        sort(all(dist[i]));
        int res = 0;
        fore(j, s){
            res += dist[i][j];
        }
        cout << res << " ";
    }
    cout << endl;
}
