/**
 * Author: Alan Choque / lounger
 * Task: D - Make Bipartite 2
 * Date: 8/7/2026 8:18:54 PM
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
    int n, m;
    cin >> n >> m;
    vvi g(n);
    vi colors(n, - 1);
    fore(i, m){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb(v);
        g[v].pb(u);
    }
    vvi components;
    fore(i, n){
        if(colors[i] != -1) continue;
        colors[i] = 0;
        queue<int> q;
        vi t(2, 0);
        q.push(i);
        while(!q.empty()){
            int u = q.front();
            q.pop();
            t[colors[u]]++;
            for(int v : g[u]){
                if(colors[v] == -1){
                    colors[v] = 1 - colors[u];
                    q.push(v);
                }else if(colors[v] == colors[u]){
                    goto done;
                }
            }
        }
        components.pb(t);
    }
    {
        ll suma = 0;
        ll res = 0;
        fore(i, SIZE(components)){
            res += (ll)(suma * (components[i][0] + components[i][1]));
            suma += components[i][0] + components[i][1];
        }
        fore(i, SIZE(components)){
            res += components[i][0] * components[i][1];
        }
        res -= m;
        cout << res << endl;
        return 0;
    }
done:
    cout << 0 << endl;
    return 0;
} 
