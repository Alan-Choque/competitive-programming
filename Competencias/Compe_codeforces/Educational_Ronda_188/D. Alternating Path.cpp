/**
 * Author: Alan Choque / zoryn
 * Task: D. Alternating Path
 * Date: 3/16/2026 11:25:54 AM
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
        vvi adj(n + 1);
        fore(i, m){
            int u, v;
            cin >> u >> v;
            adj[u].pb(v);
            adj[v].pb(u);
        }
        vi color(n + 1, -1);
        int totalBellos = 0;
        for(int i = 1; i <= n; i++){
            if(color[i] != -1) continue;
            queue<int> q;
            q.push(i);
            color[i] = 0;
            vi cont(2, 0);
            cont[0]++;
            bool bipartito = true;
            while(!q.empty()){
                int u = q.front();
                q.pop();
                for(int v : adj[u]){
                    if(color[v] == -1){
                        color[v] = 1 - color[u];
                        cont[color[v]]++;
                        q.push(v);
                    }else if(color[v] == color[u]){
                        bipartito = false;
                    }
                }
            }
            if(bipartito){
                totalBellos += max(cont[0], cont[1]);
            }
        }
        cout << totalBellos << endl;
    }
}
