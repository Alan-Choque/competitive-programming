/**
 * Author: Alan Choque / lounger
 * Task: F. Enemy is weak
 * Date: 7/2/2026 5:06:01 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <ext/pb_ds/assoc_container.hpp>
#include <ext/pb_ds/tree_policy.hpp>

using namespace std;
using namespace __gnu_pbds;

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

typedef tree<ll, null_type, less<ll>, rb_tree_tag, tree_order_statistics_node_update> ordered_set;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    vl a(n);
    fore(i, n) cin >> a[i];
    vl izq(n), der(n);
    ordered_set s;
    fore(i, n){
        ll menores = s.order_of_key(a[i]);
        izq[i] = i - menores;
        s.insert(a[i]);
    }
    s.clear();
    for(int i = n - 1; i >= 0; i--){
        der[i] = s.order_of_key(a[i]);
        s.insert(a[i]);
    }
    ll res = 0;
    fore(i, n){
        res += izq[i] * der[i];
    }
    cout << res << endl;
}
