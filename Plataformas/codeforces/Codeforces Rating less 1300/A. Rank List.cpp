/**
 * Author: Alan Choque / lounger
 * Task: A. Rank List
 * Date: 5/31/2026 2:41:54 PM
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
    int n, k;
    cin >> n >> k;
    vii a(n);
    fore(i, n){
        int x, y;
        cin >> x >> y;
        a[i].ff = x; a[i].ss = -y;
    }
    int res = 0;
    sort(all(a));
    pii target = a[n - k];
    auto lo = lower_bound(all(a), target);
    auto hi = upper_bound(all(a), target);
    cout << hi - lo << endl;
}
