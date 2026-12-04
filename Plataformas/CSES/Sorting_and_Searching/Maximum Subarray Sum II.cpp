/**
 * Author: Alan Choque / lounger
 * Task: Maximum Subarray Sum II
 * Date: 6/30/2026 1:02:41 AM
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
    int n, a, b;
    cin >> n >> a >> b;
    vl pref(n + 1, 0);
    for(int  i = 1; i <= n; i++){
        ll x;
        cin >> x;
        pref[i] = pref[i - 1] + x;
    }
    multiset<ll> ms;
    ll res = LLONG_MIN;
    for(int r = 1; r <= n; r++){
        if(r - a >= 0){
            ms.insert(pref[r - a]);
        }
        if(r - b - 1 >= 0){
            ms.erase(ms.find(pref[r - b - 1]));
        }
        if(!ms.empty()){
            res = max(res, pref[r] - *ms.begin());
        }
    }
    cout << res << '\n';
    return 0;
}
