/**
 * Author: Alan Choque / lounger
 * Task: E. Cover it!
 * Date: 8/6/2026 1:22:47 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <ostream>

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
#define out(v) for(auto &i : v) cout << i << " "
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
        fore(i, m){
            int u, v;
            cin >> u >> v;
            u--; v--;
            g[u].pb(v);
            g[v].pb(u);
        }
        vi colors(n, - 1);
        colors[0] = 0;
        queue<int> q;
        q.push(0);
        vi lista1, lista2;
        lista1.pb(1);
        while(!q.empty()){
            int u = q.front();
            q.pop();
            for(int v : g[u]){
                if(colors[v] == -1){
                    colors[v] = 1 - colors[u];
                    if(colors[v] == 0) lista1.pb(v + 1);
                    else lista2.pb(v + 1);
                    q.push(v);
                }
            }
        }
        if(SIZE(lista1) <= n / 2){
            cout << SIZE(lista1) << endl;
            out(lista1);
        }else{
            cout << SIZE(lista2) << endl;
            out(lista2);
        }
        cout << endl;
    }
}
