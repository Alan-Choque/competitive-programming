/**
 * Author: Alan Choque / lounger
 * Task: D. Yaroslav and Productivity
 * Date: 7/14/2026 11:22:52 AM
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
        int n, m;
        cin >> n >> m;
        vl a(n);
        vi b(m);
        in(a); in(b);
        sort(all(b));
        b.erase(unique(all(b)), b.end());
        vl pref(n + 1, 0);
        fore(i, n){
            pref[i + 1] = pref[i] + a[i];
        }
        ll res = 0;
        int l = 0;
        for(int x : b){
            ll suma = pref[x] - pref[l];
            res += abs(suma);
            l = x;
        }
        res += pref[n] - pref[l];
        cout << res << endl;
    }
}
