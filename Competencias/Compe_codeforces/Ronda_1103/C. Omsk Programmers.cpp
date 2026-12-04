/**
 * Author: Alan Choque / lounger
 * Task: C. Omsk Programmers
 * Date: 6/12/2026 11:33:47 AM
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
    int t;
    cin >> t;
    while(t--){
        ll a, b, x;
        cin >> a >> b >> x;
        if(x == 1){
            cout << abs(a - b) << '\n';
            continue;
        }
        ll res = abs(a - b);
        ll na = a;
        for(ll ca = 0; ; ca++){
            ll nb = b;
            for(ll cb = 0; ; cb++){
                ll act = ca + cb + abs(na - nb);
                res = min(res, act);
                if(nb == 0){
                    break;
                }
                nb /= x;
            }
            if(na == 0){
                break;
            }
            na /= x;
        }
        cout << res << '\n';
    }
}
