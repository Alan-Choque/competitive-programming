/**
 * Author: Alan Choque / lounger
 * Task: E - Find Permutation
 * Date: 9/7/2026 8:09:17 PM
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
    vi indegree(n, 0);
    fore(i, m){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb(v);
        indegree[v]++;
    }
    queue<int> q;
    int contador = 0;
    fore(i, n){
        if(indegree[i] == 0){
            q.push(i);
            contador++;
        }
    }
    if(contador > 1){
        cout << "No\n";
        return 0;
    }
    vi res(n), orden;
    int procesados = 0;
    while(!q.empty()){
        int u = q.front();
        q.pop();
        orden.pb(u);
        contador = 0;
        procesados++;
        for(int v : g[u]){
            indegree[v]--;
            if(indegree[v] == 0){
                q.push(v);
                contador++;
            }
            if(contador > 1){
                cout << "No\n";
                return 0;
            }
        }
    }
    if(procesados == n){
        fore(i, n){
            res[orden[i]] = i + 1;
        }
        cout << "Yes\n";
        out(res);
    }else{
        cout << "No\n";
    }
    return 0;
}
