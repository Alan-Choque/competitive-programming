/**
 * Author: Alan Choque / lounger
 * Task: W. RationalLee
 * Date: 7/9/2026 6:20:42 PM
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
        int n, k;
        cin >> n >> k;
        vl a(n);
        vl w(k);
        in(a);
        in(w);
        sort(all(a));
        sort(all(w));
        ll res = 0;
        ll r = n - 1;
        fore(i, k){
            res += a[r];
            if(w[i] == 1){
                res += a[r];
            }
            r--;
        }
        int l = 0;
        foree(i, k){
            if(w[i] == 1) continue;
            res += a[l];
            l += w[i] - 1;
        }
        cout << res << endl;
    }
}
