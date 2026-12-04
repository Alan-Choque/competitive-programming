/**
 * Author: Alan Choque / lounger
 * Task: A. Compute Coefficient
 * Date: 7/7/2026 2:45:44 PM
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

const int MOD = 10007;

ll binpow(ll a, ll b){
    ll res = 1;
    a %= MOD;
    while(b ){
        if(b & 1){
            res = res * a % MOD;
        }
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int a, b, k, n, m;
    cin >> a >> b >> k >> n >> m;
    vl c(n + 1);
    c[0] = 1;
    ll res = 1;
    for(int i = 1; i <= k; i++){
        for(int j = min(i, n); j >= 1; j--){
            c[j] = (c[j] + c[j - 1]) % MOD;
        }
    }
    res = c[n];
    res = res * binpow(a, n) % MOD;
    res = res * binpow(b, m) % MOD;
    cout << res << endl;
}
