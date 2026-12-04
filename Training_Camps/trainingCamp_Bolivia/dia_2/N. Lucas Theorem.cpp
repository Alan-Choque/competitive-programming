/**
 * Author: Alan Choque / lounger
 * Task: N. Lucas Theorem
 * Date: 7/7/2026 4:50:58 PM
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

ll binpow(ll a, ll b, ll p){
    ll res = 1;
    a %= p;
    while(b){
        if(b & 1) res = res * a % p;
        a = a * a % p;
        b >>= 1;
    }
    return res;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        ll n, m, p;
        cin >> n >> m >> p;
        vl f(p), f1(p);
        f[0] = 1;
        for(int i = 1; i < p; i++){
            f[i] = f[i - 1] * i % p;
        }
        f1[p - 1] = binpow(f[p - 1], p - 2, p);
        for(int i = p - 1; i >= 1; i--){
            f1[i - 1] = f1[i] * i % p;
        }
        auto C = [&](ll a, ll b){
            if(b > a) return (ll)0;
            return f[a] * f1[b] % p * f1[a - b] % p;
        };
        ll N = n + m;
        ll K = m;
        ll res = 1;
        while(N || K){
            ll ni = N % p;
            ll ki = K % p;
            if(ki > ni){
                res = 0;
                break;
            }
            res = res * C(ni, ki) % p;
            N /= p;
            K /= p;
        }
        cout << res << endl;
    }
}
