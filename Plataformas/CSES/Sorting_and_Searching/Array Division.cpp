/**
 * Author: Alan Choque / lounger
 * Task: Array Division
 * Date: 6/29/2026 5:04:19 PM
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
    int n, k;
    cin >> n >> k;
    vl a(n);
    ll l = 0, r = 0;
    fore(i, n){
        cin >> a[i];
        r += a[i];
        l = max(l, a[i]);
    }
    auto ok = [&](ll x){
        int partes = 1;
        ll suma = 0;
        fore(i, n){
            if(suma + a[i] <= x){
                suma += a[i];
            }else{
                partes++;
                suma = a[i];
            }
        }
        return partes <= k;
    };
    while(l < r){
        ll mid = (l + r) >> 1;
        if(ok(mid)){
            r = mid;
        }else{
            l = mid + 1;
        }
    }
    cout << l << endl;
}
