/**
 * Author: Alan Choque / lounger
 * Task: D. Beautiful Graph
 * Date: 8/7/2026 10:55:18 PM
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

const ll MOD = 998244353;

ll binpow(ll a, ll b){
    ll res = 1;
    while(b){
        if(b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n, m;
        cin >> n >> m;
        vvi g(n);
        vl pw2(n + 1);
        pw2[0] = 1;
        for(int i = 1; i <= n; i++){
            pw2[i] = pw2[i - 1] * 2 % MOD;
        }
        vi colors(n, -1);
        fore(i, m){
            int u , v;
            cin >> u >> v;
            u--; v--;
            g[u].pb(v);
            g[v].pb(u);
        }
        bool ok = true;
        ll res = 1;
        fore(i, n){
            if(colors[i] != -1) continue;
            colors[i] = 0;
            ll pares = 0, impares = 0;
            queue<int> q;
            q.push(i);
            while(!q.empty()){
                int u = q.front();
                q.pop();
                if(colors[u] == 1) impares++;
                else pares++;
                for(int v : g[u]){
                    if(colors[v] == -1){
                        colors[v] = 1 - colors[u];
                        q.push(v);
                    }else if(colors[v] == colors[u]){
                        ok = false;
                    }
                }
            }
            ll ways = (pw2[pares] + pw2[impares]) % MOD;
            res = res * ways % MOD;
        }
        if(!ok){
            cout << 0 << endl;
        }else{
            cout << res << endl;
        }
    }
} 
