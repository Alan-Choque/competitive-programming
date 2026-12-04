/**
 * Author: Alan Choque / lounger
 * Task: C. Max Substitution
 * Date: 11/15/2026 11:30:35 AM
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

const ll mod = 1e9 + 7;

ll modpot(ll a, ll b){
    ll r = 1;
    a %= mod;
    while(b){
        if(b % 2) r = r * a % mod;
        a = a * a % mod;
        b /= 2;
    }
    return r;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        vl a(n);
        in(a);
        sort(rall(a));
        ll res = 0;
        fore(i, n){
            if(i > 0 && a[i] == a[i-1]) break;
            res = (res + modpot(a[i], i)) % mod;
            ll sig = (i + 1 < n ?  a[i + 1] : 0);
            if(sig == a[i]) break;
            ll cont = modpot(a[i] - 1, i + 1);
            cont -= modpot(sig, i + 1);
            res = (res + cont % mod + mod) % mod;
        }
        cout << res << endl;
    }
}
