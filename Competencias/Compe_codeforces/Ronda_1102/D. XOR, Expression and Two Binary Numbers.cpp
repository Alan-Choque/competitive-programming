/**
 * Author: Alan Choque / lounger
 * Task: D. XOR, Expression and Two Binary Numbers
 * Date: 6/7/2026 11:33:59 AM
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
        ll n, k;
        cin >> n >> k;
        string a, b;
        cin >> a >> b;
        ll A = 0, B = 0, C = 0;
        fore(i, n){
            if(a[i] == '1') A++;
            if(b[i] == '1') B++;
            if(a[i] != b[i]) C++;
        }
        ll p = (ll)1 << k;
        ll ca, cb, cc;
        if(k % 2 == 1){
            ca = cb = cc = (p + 1) / 3;
        }else{
            ca = cb = (p + 2) / 3;
            cc = (p - 1) / 3;
        }
        ll res = 0;
        res += ca * A * (n - A);
        res += cb * B * (n - B);
        res += cc * C * (n - C);
        cout << res << endl;
    }
}
