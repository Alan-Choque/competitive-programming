/**
 * Author: Alan Choque / zoryn
 * Task: B. Mickey Mouse Constructive
 * Date: 3/28/2026 11:19:58 AM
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

ll divs(ll n){
    if(n == 0) return 1;
    ll c = 0;
    for(ll i = 1; i * i <= n ; i++){
        if(n % i == 0){
            c++;
            if(i * i != n){
                c++;
            }
        }
    }
    return c;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        ll x, y;
        cin >> x >> y;
        ll diff = abs(x - y);
        ll res;
        if(diff == 0){
            res = 1;
        }else{
            res = divs(diff);
        }
        cout << res % 676767677 << endl;
        for(ll i = 0; i < x; i++){
            cout << 1 << " ";
        }
        for(ll i = 0; i < y; i++){
            cout << -1 << " ";
        }
        cout << endl;
    }
}
