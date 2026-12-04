/**
 * Author: Alan Choque / lounger
 * Task: C. Carrots for Rabbits
 * Date: 7/2/2026 4:59:06 PM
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

ll costo(ll x, ll p){
    ll q = x / p;
    ll r = x % p;
    return r * (q + 1) * (q + 1) + (p - r) * q * q;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, k;
    cin >> n >> k;
    vl a(n);
    in(a);
    vl partes(n, 1);
    ll res = 0;
    priority_queue<pair<ll, int>> g;
    fore(i, n){
        res += a[i] * a[i];
        if(a[i] > 1){
            ll ganancia = costo(a[i], 1) - costo(a[i], 2);
            g.push({ganancia, i});
        }
    }
    int piezas = n;
    while(piezas < k){
        auto [ganancia, id] = g.top();
        g.pop();
        res -= ganancia;
        partes[id]++;
        piezas++;
        if(partes[id] < a[id]){
            ll nueva = costo(a[id], partes[id]) - costo(a[id], partes[id] + 1);
            g.push({nueva, id});
        }
    }
    cout << res << endl;
}
