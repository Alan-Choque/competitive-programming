/**
 * Author: Alan Choque / lounger
 * Task: B. Jzzhu and Sequences
 * Date: 6/4/2026 11:47:02 PM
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

const int MAXN = 2*1e9;

const int MOD = 1000000007;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll x, y, n;
    cin >> x >> y >> n;
    vl v(6);
    v[0] = x; v[1] = y; v[2] = y - x; v[3] = -x; v[4] = -y; v[5] = x - y;
    ll res = --n % 6;
    res = (v[res] % MOD + MOD) % MOD;
    cout << res << '\n';
}
