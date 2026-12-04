/**
 * Author: Alan Choque / zoryn
 * Task: H. Reflect Sort
 * Date: 3/7/2026 10:08:44 PM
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
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    vl a(n);
    in(a);
    ll S = 0, g = 0;
    for(int i = 0; i < n - 1; i++){
        ll d = a[i + 1] - a[i];
        S+=abs(d);
        g = std::gcd(g, abs(d));
    }
    if(g == 0){
        cout << a[n - 1] << endl;
    }else{
        ll minres = S + 1;
        ll mod = 2 * g;
        ll rem = (minres % mod + mod) % mod;
        ll target = (a[n - 1] % mod + mod) % mod;
        ll diff = (target - rem + mod) % mod;
        cout << minres + diff << endl;
    }
    return 0;
}
