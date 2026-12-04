/**
 * Author: Alan Choque / zoryn
 * Task: D1. Tree Orientation (Easy Version)
 * Date: 3/14/2026 11:49:56 AM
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
void solve(){
        int n;
        cin >> n;
        vector<string> s(n);
        in(s);
        vii edge;
        fore(i ,n){
            fore(j, n){
                if(i == j || s[i][j] == '0') continue;
                bool directa = true;
                fore(k, n){
                    if(k != i && k != j && s[i][k] == '1' && s[k][j] == '1' ){
                        directa = false;
                        break;
                    }
                }
                if(directa) edge.pb({i + 1, j + 1});
            }
        }
        if(SIZE(edge) != n - 1){
            cout << "No\n";
            return;
        }
        vvi adj_und(n);
        for(auto e : edge){
            adj_und[e.ff - 1].pb(e.ss - 1);
            adj_und[e.ss - 1].pb(e.ff - 1);
        }
        queue<int> qu;
        qu.push(0);
        vi vis_und(n, 0);
        vis_und[0] = 1;
        int comp = 0;
        while(!qu.empty()){
            int u = qu.front(); qu.pop();
            comp++;
            for(int v : adj_und[u]){
                if(!vis_und[v]){
                    vis_und[v] = 1;
                    qu.push(v);
                }
            }
        }
        if(comp != n){
            cout << "No\n";
            return;
        }
        vvi adj(n);
        for(auto e : edge) adj[e.ff - 1].pb(e.ss - 1);
        fore(i, n){
            vi vis(n, 0);
            queue<int> q;
            q.push(i);
            vis[i] = 1;
            while(!q.empty()){
                int u = q.front();
                q.pop();
                if(s[i][u] == '0'){
                    cout << "No\n";
                    return;
                }
                for(int v : adj[u]){
                    if(!vis[v]){
                        vis[v] = 1;
                        q.push(v);
                    }
                }
            }
            fore(j, n) if(s[i][j] == '1' && !vis[j]) {cout << "NO" << endl; return;}
        }
        cout << "Yes\n";
        for(auto e : edge) cout << e.ff << " " << e.ss << endl;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        solve();
    }
}
