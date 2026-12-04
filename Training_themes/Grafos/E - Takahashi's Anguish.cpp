/**
 * Author: Alan Choque / lounger
 * Task: E - Takahashi's Anguish
 * Date: 8/17/2026 12:01:41 PM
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

vl g, odio;
ll minimo = 4e18;
vi state;
void dfs(int u){
    state[u] = 1;
    int v = g[u];
    if(state[v] == 0){
        dfs(v);
    }else if(state[v] == 1){
        int cur = v;
        do{
            minimo = min(minimo, odio[cur]);
            cur = g[cur];
        }while(cur != v);
    }
    state[u] = 2;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    g.resize(n);
    odio.resize(n);
    state.assign(n, 0);
    fore(i, n){
        int x;
        cin >> x;
        x--;
        g[i] = x;
    }
    in(odio);
    ll res = 0;
    fore(i, n){
        if(state[i] == 0){
            minimo = 4e18;
            dfs(i);
            if(minimo != 4e18) res += minimo;
        }
    }
    cout << res << endl;

}
