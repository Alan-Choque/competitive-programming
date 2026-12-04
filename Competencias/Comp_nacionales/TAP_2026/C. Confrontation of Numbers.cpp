/**
 * Author: Alan Choque / lounger
 * Task: C. Confrontation of Numbers
 * Date: 9/5/2026 3:13:44 PM
 * "Code beyond limits, Road to World Finals."
 */
#include <algorithm>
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
    vl a(n), b(n);
    in(a); in(b);
    ll INF = 41e8;
    ll lo = -INF, hi = INF;
    for(int i = n - 1;  i >= 0 && lo <= hi; i--){
        ll alo = lo; ll ahi = hi;
        lo = max(alo, min(a[i], hi));
        hi = min(ahi, min(b[i], hi));
    }
    if(lo > hi){
        cout << lo << endl;
    }else{
        cout << max(lo, min(0LL, hi));
    }
}
