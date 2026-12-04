/**
 * Author: Alan Choque / lounger
 * Task: C. Nim Game Is XOR Game
 * Date: 6/27/2026 11:39:59 AM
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
        ll x = 0;
        int posi = 0;
        fore(i, n){
            x ^= a[i];
            if(a[i] > 0) posi++;
        }
        if(posi <= 1){
            cout << 0 << endl;
            continue;
        }
        ll res = 0;
        if(x == 0) res++;
        fore(i, n){
            ll bi = x ^ a[i];
            if(bi < a[i]){
                res++;
                res %= MOD;
            }
        }
        cout << res % MOD << endl;
    }
}
