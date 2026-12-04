/**
 * Author: Alan Choque / lounger
 * Task: G. Gambling Nim
 * Date: 7/23/2026 3:17:31 PM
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

ll base[61];
bool ins(ll x){
    for(int i = 60; i >= 0; i--){
        if(!(x & (1LL << i))) continue;
        if(base[i]){
            x ^= base[i];
        }else{
            base[i] = x;
            return true;
        }
    }
    return false;
}

bool ok(ll x){
    for(int i = 60; i >= 0; i--){
        if(!(x & (1LL << i))) continue;
        if(base[i]){
            x ^= base[i];
        }else{
            return false;
        }
    }
    return true;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    vl a(n), b(n);
    ll xr = 0;
    fore(i, n){
        cin >> a[i] >> b[i];
        xr ^= a[i];
    }
    int rango = 0;
    fore(i, n){
        ll cambio = a[i] ^ b[i];
        if(ins(cambio)){
            rango++;
        }
    }
    if(!ok(xr)){
        cout << "1/1\n";
        return 0;
    }
    ll q = (1LL << rango);
    ll p = q - 1;
    cout << p << "/" << q << endl;
    return 0;
}
