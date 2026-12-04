/**
 * Author: Alan Choque / lounger
 * Task: Distinct Values Subarrays II
 * Date: 6/28/2026 11:49:00 PM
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
    vl a(n);
    in(a);
    int l = 0;
    ll res = 0;
    map<ll, int> f;
    fore(r, n){
        f[a[r]]++;
        while(SIZE(f) > k){
            f[a[l]]--;
            if(f[a[l]] == 0){
                f.erase(a[l]);
            }
            l++;
        }
        res += r - l + 1;
    }
    cout << res << endl;
    return 0;
}
