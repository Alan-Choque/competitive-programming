/**
 * Author: Alan Choque / lounger
 * Task: B. foodbreak
 * Date: 7/17/2026 2:18:44 PM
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
    ll t;
    cin >> n >> t;
    vll a(n);
    fore(i, n){
        cin >> a[i].ff >> a[i].ss;
    }
    sort(all(a));
    ll res = 0;
    ll fin = 0;
    for(auto [l, r] : a){
        if(l > fin){
            res = max(res, l - fin);
        }
        fin = max(fin, r);
    }
    res = max(res, t -fin);
    cout << res << endl;
}
