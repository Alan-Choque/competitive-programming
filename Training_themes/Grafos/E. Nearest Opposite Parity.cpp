/**
 * Author: Alan Choque / lounger
 * Task: E. Nearest Opposite Parity
 * Date: 9/14/2026 3:17:07 AM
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
    int n;
    cin >> n;
    vvi g(n);
    vi a(n);
    vi pares, impares;
    fore(i, n){
        cin >> a[i];
        if(a[i] % 2 == 0){
            pares.pb(i);
        }else{
            impares.pb(i);
        }
    }
    in(a);
    vi distPar(n, -1);
    vi distImpar(n , -1);
    fore(i, n){
        if(i + a[i] < n){
            g[i + a[i]].pb(i);
        }
        if(i - a[i] >= 0){
            g[i - a[i]].pb(i);
        }
    }
    queue<int> q;
    for(int x : pares){
        distPar[x] = 0;
        q.push(x);
    }
    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(int v : g[u]){
            if(distPar[v] == -1){
                distPar[v] = distPar[u] + 1;
                q.push(v);
            }
        }
    }
    for(int x : impares){
        distImpar[x] = 0;
        q.push(x);
    }
    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(int v : g[u]){
            if(distImpar[v] == -1){
                distImpar[v] = distImpar[u] + 1;
                q.push(v);
            }
        }
    }
    fore(i, n){
        if(a[i] % 2 == 0){
            cout << distImpar[i] << " ";
        }else{
            cout << distPar[i] << " ";
        }
    }
}
