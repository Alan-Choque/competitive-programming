/**
 * Author: Alan Choque / lounger
 * Task: A. Timofey and a tree
 * Date: 7/28/2026 1:27:05 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <cinttypes>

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

int n;
vvi adj;
vi color;

bool dfs(int u, int padre, int colorEsp){
    if(color[u] != colorEsp){
        return false;
    }
    for(int v : adj[u]){
        if(v == padre) continue;
        if(!dfs(v, u, colorEsp)){
            return false;
        }
    }
    return true;
}

bool verfico(int raiz){
    for(int v: adj[raiz]){
        if(!dfs(v, raiz, color[v])){
            return false;
        }
    }
    return true;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n;
    adj.resize(n + 1);
    color.resize(n + 1);
    fore(i, n - 1){
        int u, v;
        cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    for(int i = 1;  i<= n; i++){
        cin >> color[i];
    }
    int a = -1, b = -1;
    for(int u = 1; u <= n; u++){
        for(int v : adj[u]){
            if(color[u] != color[v]){
                a = u;
                b = v;
                break;
            }
        }
        if(a != -1){
            break;
        }
    }
    if(a == -1){
        cout << "YES\n";
        cout << 1 << endl;
        return 0;
    }
    if(verfico(a)){
        cout << "YES\n";
        cout << a << endl;
    }else if(verfico(b)){
        cout << "YES\n";
        cout << b << endl;
    }else{
        cout << "NO\n";
    }
}
