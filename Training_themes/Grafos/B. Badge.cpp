/**
 * Author: Alan Choque / lounger
 * Task: B. Badge
 * Date: 8/15/2026 1:16:43 PM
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
vector<bool> visited;

int dfs(int u){
    if(visited[u]) return u;
    visited[u] = true;
    return dfs(g[u]);
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    g.resize(n);
    fore(i, n){
        int x;
        cin >> x;
        x--;
        g[i] = x;
    }
    fore(i, n){
        visited.assign(n, false);
        cout << dfs(i) + 1 << " ";
    }
    cout << endl;

    
}
