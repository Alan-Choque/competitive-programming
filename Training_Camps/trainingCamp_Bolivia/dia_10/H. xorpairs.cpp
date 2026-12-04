/**
 * Author: Alan Choque / lounger
 * Task: H. xorpairs
 * Date: 7/17/2026 2:57:23 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <string>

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
ll suma[11][16];

void precalc(){
    fore(x, 16){
        suma[0][x] = x;
    }
    for(int i = 1; i <= 10; i++){
        fore(x, 16){
            fore(d, 10){
                suma[i][x] += suma[i - 1][x ^ d];
                suma[i][x] %= MOD;
            }
        }
    }
}

ll pref(ll x){
    if(x < 0) return 0;
    string s = to_string(x);
    ll res = 0;
    int xr = 0;
    fore(i, SIZE(s)){
        int digi = s[i] - '0';
        int f = SIZE(s) - i - 1;
        fore(j, digi){
            res += suma[f][xr ^ j];
            res %= MOD;
        }
        xr ^= digi;
    }
    res += xr;
    res %= MOD;
    return res;
    
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    precalc();
    int n;
    cin >> n;
    vl a(n);
    in(a);
    sort(all(a));
    ll res = 0;
    fore(i, n){
        ll r = pref(a[i]);
        ll l = pref(a[i] - 1);
        res += (1LL * i * r) % MOD;
        res %= MOD;
        res -= (1LL * (n - i - 1) * l) % MOD;
        res %= MOD;
    }
    if(res < 0){
        res += MOD;
    }
    cout << res << endl;

}
