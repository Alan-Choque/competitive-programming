/**
 * Author: Alan Choque / lounger
 * Task: C. GCD Treasury
 * Date: 9/25/2026 11:14:59 AM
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
    int t;
    cin >> t;
    while(t--){
        ll n, x;
        cin >> n >> x;
        vi a(n);
        in(a);
        ll aux = x;
        vi primos;
        for(int p = 2; p <= aux /p ; p++){
            if(aux % p == 0){
                primos.pb(p);
                while(aux % p == 0){
                    aux /= p;
                }
            }
        }
        if(aux > 1){
            primos.pb(aux);
        }
        ll ans = 0;
        for(ll p : primos){
            ll res = 0;
            for(ll v : a){
                if(v % p == 0){
                    res += v;
                }
            }
            ans = max(res, ans);
        }
        cout << ans << endl;
    }
}
