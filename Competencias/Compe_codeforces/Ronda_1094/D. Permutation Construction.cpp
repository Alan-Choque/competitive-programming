/**
 * Author: Alan Choque / zoryn
 * Task: D. Permutation Construction
 * Date: 4/25/2026 10:48:49 AM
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
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        vl a(n);
        in(a);
        vector<pair<ll, int>> ord;
        ll pref = 0;
        fore(i, n){
            ord.pb({pref, i});
            pref += a[i];
        }
        sort(all(ord));
        vi p(n);
        fore(i, n){
            p[ord[i].ss] = n - i;
        }
        out(p);
        cout << '\n';
    }
}
