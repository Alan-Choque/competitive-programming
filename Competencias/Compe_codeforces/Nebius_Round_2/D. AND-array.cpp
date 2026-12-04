/**
 * Author: Alan Choque / zoryn
 * Task: D. AND-array
 * Date: 3/28/2026 12:05:47 PM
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

const ll MOD = 1e9 + 7;
const int MAXN = 100005;

ll factores[MAXN], invFac[MAXN];

ll powe(ll base, ll exp){
    ll res = 1;
    base %= MOD;
    while(exp > 0){
        if(exp % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        exp /= 2;
    }
    return res;
}

ll modInvertido(ll n){
    return powe(n, MOD - 2);
}

void precomputar(){
    factores[0] = 1;
    invFac[0] = 1;
    for(int i = 1; i < MAXN; i++){
        factores[i] = (factores[i - 1] * i) % MOD;
    }
    invFac[MAXN - 1] = modInvertido(factores[MAXN - 1]);
    for(int i = MAXN - 2; i >= 1; i--){
        invFac[i] = (invFac[i + 1] * (i + 1)) % MOD;
    }
}

ll combi(int n, int r){
    if(r < 0 || r > n) return 0;
    ll num = factores[n];
    ll den = (invFac[r] * invFac[n - r]) % MOD;
    return (num * den) % MOD;
}  

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    precomputar();
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        vl b(n + 1);
        for(int i = 1; i <= n; i++){
            cin >> b[i];
        }
        vl a(n + 1, 0);
        vi k;
        for(int i = n; i >= 1; i--){
            ll actual = 0;
            for(int nk : k){
                actual = (actual + combi(nk, i) * a[nk]) % MOD;
            }
            a[i] = (b[i] - actual + MOD) % MOD;
            if(a[i] != 0){
                k.pb(i);
            }
        }
        vl res(n + 1, 0);
        res[n] = a[n];
        for(int i = n - 1; i >= 1; i--){
            res[i] = (res[i + 1] + a[i]) % MOD;
        }
        for(int i = 1; i <= n; i++){
            cout << res[i] << " ";
        }
        cout << "\n";
    }
}
