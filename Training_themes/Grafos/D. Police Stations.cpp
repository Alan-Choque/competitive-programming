/**
 * Author: Alan Choque / lounger
 * Task: D. Police Stations
 * Date: 9/14/2026 9:19:51 AM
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
    int n, k, d;
    cin >> n >> k >> d;
    vector<vii> g(n);
    queue<int> q;
    vector<bool> visited(n, false);
    vector<bool> used(n - 1, false);
    fore(i, k){
        int x;
        cin >> x;
        x--;
        visited[x] = true;
        q.push(x);
    }
    fore(i, n - 1){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb({v, i});
        g[v].pb({u, i});
    }
    while(!q.empty()){
        auto u = q.front();
        q.pop();
        for(auto [v,id] : g[u]){
            if(!visited[v]){
                visited[v] = true;
                used[id] = true;
                q.push(v);
            }
        }
    }
    vi res;
    fore(i, n - 1){
        if(!used[i]){
            res.pb(i + 1);
        }
    }
    cout << SIZE(res) << endl;
    out(res);
}
