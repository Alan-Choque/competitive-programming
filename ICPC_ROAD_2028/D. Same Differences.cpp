/**
 * Author: Alan Choque / lounger
 * Task: D. Same Differences
 * Date: 10/18/2026 1:01:37 AM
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

ll combi(int n, int r){
    if(r < 0 || r > n) return 0;
    if(r > n - r) r = n - r;
    ll res = 1;
    fore(i, r){
        res *= (n- i);
        res /= (i + 1);
    }
    return res;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        vl a(n);
        vl prefix(n + 1, 0);
        map<ll, ll> mp;
        fore(i, n){
            cin >> a[i];
            prefix[i + 1] = a[i] -  i;
            mp[prefix[i + 1]]++;
        }
        ll res = 0;
        for(auto [num, valor] : mp){
            if(valor > 1){
                res += valor * (valor - 1) / 2;
            }
        }
        cout << res << endl;
    }
}
