/**
 * Author: Alan Choque / lounger
 * Task: W. Weird Grouping
 * Date: 7/7/2026 4:36:24 PM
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

const ll MOD = 1000000007;

ll binpow(ll a, ll b){
    ll res = 1;
    a %= MOD;
    while(b){
        if(b  & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m;
    cin >> n >> m;
    ll usados = 0;
    fore(i, m){
        ll c;
        cin >> c;
        usados += c + 1;
    }
    ll restantes = n - usados;
    ll arr = restantes + m - 1;
    vl f(n + 1), f1(n + 1);
     f[0] = 1;
    for(int i = 1; i <= n; i++){
        f[i] = f[i - 1] * i % MOD;
    }
    f1[n] = binpow(f[n], MOD - 2);
    for(int i = n; i >= 1; i--){
        f1[i - 1] = f1[i] * i % MOD;
    }
   ll res = f[arr];
    res = res * f1[m - 1] % MOD;
    res = res * f1[restantes] % MOD;
    cout << res << endl;
}
