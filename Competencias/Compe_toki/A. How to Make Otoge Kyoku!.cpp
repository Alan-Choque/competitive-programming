/**
 * Author: Alan Choque / lounger
 * Task: A. How to Make Otoge Kyoku!
 * Date: 11/29/2026 12:06:43 AM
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
    int n, q;
    cin >> n >> q;
    vll a;
    ll mini = 100, maxi = 0;
    fore(i,n){
        ll c, d;
        cin >> c >> d;
        mini = min(mini, c);
        maxi = max(maxi, c);
    }
    while(q--){
        int x;
        cin >> x;
        if(x == 2){
            ll a,b;
            cin >> a>> b;
            ll res = max(a*mini+b*(100 - mini), a*maxi + b*(100-maxi));
            cout << res << endl;
        }else{
            ll c, d;
            cin >>c >> d;
            mini = min(mini, c);
            maxi = max(maxi, c);
        }
    }
}
