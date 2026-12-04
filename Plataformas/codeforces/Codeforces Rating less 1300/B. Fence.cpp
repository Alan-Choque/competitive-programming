/**
 * Author: Alan Choque / lounger
 * Task: B. Fence
 * Date: 3/29/2026 10:09:03 PM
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
    vi a(n);
    in(a);
    vi pref(n + 1, 0);
    vii dp;
    for(int i = 0; i < n; i++){
        pref[i + 1] = a[i] + pref[i];
    }
    ll mini = 1e18;
    int idx = 0;
    for(int i = k; i <= n; i++){
        ll act = pref[i] - pref[i - k];
        if(act < mini){
            mini = act;
            idx = i - k + 1;
        }
    }
    cout << idx << endl;
}
