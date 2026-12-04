/**
 * Author: Alan Choque / zoryn
 * Task: F. Sum of Fractions
 * Date: 3/16/2026 12:34:22 PM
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

ll pot(ll b, ll e){
    ll res = 1;
    b %= MOD;
    while(e > 0){
        if(e % 2 == 1) res = (res * b) % MOD;
        b = (b * b) % MOD;
        e /= 2;
    }
    return res;
}

ll inv(ll n){
    return pot(n, MOD - 2);
}

struct Dato {
    ll v, c, inv_v;
    bool operator<(const Dato& otro) const {
        return v < otro.v;
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    vl a(n + 1);
    for(int i = 1; i <= n; i++){
        cin >> a[i];
    }
    vl k(m);
    in(k);
    ll base = 0;
    vi izq(n + 1, 0), der(n + 1, n + 1);
    vi pila;
    for(int i = 1; i <= n; i++){
        while(!pila.empty() && a[pila.back()] > a[i]){
            pila.pop_back();
        }
        if(!pila.empty()){
            izq[i] = pila.back();
        } else {
            izq[i] = 0;
        }
        pila.pb(i);
    }
    pila.clear();
    for(int i = n; i >= 1; i--){
        while(!pila.empty() && a[pila.back()] >= a[i]){
            pila.pop_back();
        }
        if(!pila.empty()){
            der[i] = pila.back();
        } else {
            der[i] = n + 1;
        }
        pila.pb(i);
    }
    vector<Dato> ev;
    for(int i = 1; i <= n; i++){
        ll inv_v = inv(a[i]);
        ll peso = (ll)(i - izq[i]) * (der[i] - i) % MOD;
        ev.pb({a[i], peso, inv_v});
        
        ll peso_base = (ll)i * (n - i + 1) % MOD;
        base = (base + peso_base * inv_v) % MOD;
    }
    sort(all(ev));
    ll sum1 = 0;
    ll sum2 = 0;
    ll sum3 = 0;
    for(auto &e : ev){
        sum2 = (sum2 + e.c * e.inv_v) % MOD;
    }
    int pos = 0;
    fore(j, m){
        ll act = k[j];   
        while(pos < n && ev[pos].v <= act){
            ll val = ev[pos].v;
            ll cant = ev[pos].c;
            ll inv_val = ev[pos].inv_v;
            sum2 = (sum2 - (cant * inv_val % MOD) + MOD) % MOD;
            sum1 = (sum1 + cant) % MOD;
            ll t1 = (2 - val % MOD - inv_val + 2 * MOD) % MOD;
            ll t2 = (cant * t1) % MOD;
            sum3 = (sum3 + t2) % MOD;
            pos++;
        }
        ll res = (base + act % MOD * (sum2 + sum1) % MOD + sum3) % MOD;
        cout << res << (j == m - 1 ? "" : " ");
    }
    cout << "\n";
}
