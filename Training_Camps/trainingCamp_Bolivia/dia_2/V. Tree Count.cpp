/**
 * Author: Alan Choque / lounger
 * Task: V. Tree Count
 * Date: 7/7/2026 6:30:25 PM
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
    int n;
    cin >> n;
    vi a(n);
    in(a);
    vi primos;
    for(int i = 2; i <= n; i++){
        bool ok = true;
        for(int j = 2; j * j <= i; j++){
            if(i % j == 0){
                ok = false;
                break;
            }
        }
        if(ok) primos.pb(i);
    }
    ll res = 1;
    for(auto p : primos){
        int e = pow(n -2, p);
        for(auto x : a){
            e -= pow(x - 1, p);
        }
        while(e--){
            res *= p;
        }
    }
    cout << res << endl;
}
