/**
 * Author: Alan Choque / lounger
 * Task: C. New Year Bonus Grant
 * Date: 7/6/2026 3:01:35 PM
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
    freopen("grant.in", "r", stdin);
    freopen("grant.out", "w", stdout);
    int n;
    cin >> n;
    vi a(n + 1, 0);
    vi visi(n + 1, 0);
    vi res;
    for(int i = 2; i <= n; i++){
        cin >> a[i];
    }
    for(int i = n; i >= 2; i--){
        int jefe = a[i];
        if(!visi[i] && !visi[jefe]){
            visi[i] = 1;
            visi[jefe] = 1;
            res.pb(i);
        }
    }
    sort(all(res));
    cout << (ll)(1000 * SIZE(res)) << endl;
    out(res);
}
