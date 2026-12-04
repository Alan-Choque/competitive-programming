/**
 * Author: Alan Choque / lounger
 * Task: J. Computational ethnography
 * Date: 7/16/2026 4:16:59 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <cmath>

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

ll alr(ll x){
    ll res = 0;
    while(x > 0){
        res = res * 10 + x % 10;
        x /= 10;
    }
    return res;
}

bool escuadro(ll x){
    ll r = sqrt(x);
    while((r + 1) * (r + 1) <= x){\
        r++;
    }
    while(r * r> x){
        r--;
    }
    return r * r == x;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll a, b;
    ll resp = 0;
    cin >> a >> b;
    for(int i = 1; i * i <= b; i++){
        ll num = i * i;
        if(num % 10 == 0){
            continue;
        }
        if(num < a){
            continue;
        }
        ll rev = alr(num);
        if(escuadro(rev)){
            resp++;
        }

    }
    cout << resp << endl;
}
