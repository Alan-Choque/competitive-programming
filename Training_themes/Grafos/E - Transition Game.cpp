/**
 * Author: Alan Choque / lounger
 * Task: E - Transition Game
 * Date: 8/15/2026 9:32:12 PM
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

vi g;
vi state;
vi depth;
int res = 0;

void dfs(int u){
    state[u] = 1;
    int v = g[u];
    if(state[v] == 0){
        depth[v] = depth[u] + 1;
        dfs(v);
    }else if(state[v] == 1){
        res += depth[u] - depth[v] + 1;
    }
    state[u] = 2;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    g.resize(n);
    state.assign(n, 0);
    depth.resize(n);
    fore(i, n){
        int x;
        cin >> x;
        x--;
        g[i] = x;
    }
    fore(i, n){
        if(state[i] == 0){
            depth[i] = 0;
            dfs(i);
        }
    }
    cout << res << endl;
}
