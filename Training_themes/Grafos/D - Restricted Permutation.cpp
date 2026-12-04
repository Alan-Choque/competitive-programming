/**
 * Author: Alan Choque / lounger
 * Task: D - Restricted Permutation
 * Date: 9/7/2026 1:37:27 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <queue>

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
    priority_queue<int, vi, greater<int>> q;
    fore(i, m){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb(v);
        indegree[v]++;
    }
    fore(i, n){
        if(indegree[i] == 0){
            q.push(i);
        }
    }
    int procesados = 0;
    vi orden;
    while(!q.empty()){
        auto u = q.top();
        q.pop();
        procesados++;
        orden.pb(u + 1);
        for(int v : g[u]){
            indegree[v]--;
            if(indegree[v] == 0){
                q.push(v);
            }
        }
    }
    if(procesados == n){
        if(SIZE(orden) != n){
            cout << -1 << endl;
        }else{
            /*sort(all(orden), [](const pii a, pii b){
                    if(a.ff != b.ff) return a.ss < b.ss;
                    return a.ff > b.ff;
                    });
            for(auto [u, idx] : orden){
                cout << u << " ";
            }*/
            out(orden);
        }
    }else{
        cout << -1 << endl;
    }
}

