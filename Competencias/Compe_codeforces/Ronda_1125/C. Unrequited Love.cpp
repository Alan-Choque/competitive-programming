/**
 * Author: Alan Choque / lounger
 * Task: C. Unrequited Love
 * Date: 10/7/2026 11:18:27 AM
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
        vl v(n - 4);
        for(int i = 0; i + 4 < n; i++){
            v[i] = a[i] + a[i + 2] - a[i + 4];
        }
        map<ll, ll> cnt;
        ll res = 0;
        for(ll x : v){
            res += cnt[x];
            cnt[x]++;
        }
        for(int i = 0; i < SIZE(v); i++){
            if(i + 2 < SIZE(v) && v[i] == v[i + 2]){
                res--;
            }
            if(i + 4 < SIZE(v) && v[i] == v[i + 4]){
                res--;
            }
        }
        cout << res << endl;
    }
}
