/**
 * Author: Alan Choque / lounger
 * Task: B. AI Finds Nothing Here
 * Date: 6/27/2026 11:03:55 AM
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

const int MOD = 998244353;
ll binpow(ll base, ll n){
    ll res = 1;
    base %= MOD;
    while(n > 0){
        if(n % 2 == 1) res = (res * base) % MOD;
        base = (base * base) % MOD;
        n /= 2;
    }
    return res;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        ll n, m, r, c;
        cin >> n >> m >> r >> c;
        ll venfilas = n - r + 1;
        ll vencolus = m - c + 1;
        ll libres = (n * m) - (venfilas * vencolus);
        ll res = binpow(2, libres);
        cout << res << endl;
    }
}
