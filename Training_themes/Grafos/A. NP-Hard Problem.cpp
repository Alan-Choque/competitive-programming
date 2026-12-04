/**
 * Author: Alan Choque / lounger
 * Task: A. NP-Hard Problem
 * Date: 8/6/2026 12:43:08 PM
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
#define out(v) for(auto &i : v) cout << i + 1 << " ";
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
    vvi g(n);
    fore(i, m){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb(v);
        g[v].pb(u);
    }
    vi colors(n , -1);
    vi p, a;
    fore(i, n){
        if(colors[i] != -1 || g[i].empty()) continue;
        queue<int> q;
        q.push(i);
        colors[i] = 0;
        p.pb(i);
        while(!q.empty()){
            int u = q.front();
            q.pop();
            for(int v : g[u]){
                if(colors[v] == -1){
                    colors[v] = 1 - colors[u];
                    if(colors[v] == 1){
                        a.pb(v);
                    }else{
                        p.pb(v);
                    }
                    q.push(v);
                }else if(colors[v] == colors[u]){
                    cout << -1 << endl;
                    return 0;
                }
            }
        }
    }
    cout << SIZE(a) << endl;
    out(a);
    cout << endl;
    cout << SIZE(p) << endl;
    out(p);
    cout << endl;
}
