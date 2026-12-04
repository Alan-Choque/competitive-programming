/**
 * Author: Alan Choque / lounger
 * Task: D. Decidophobia
 * Date: 6/27/2026 11:59:09 AM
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
        int n, d;
        cin >> n >> d;
        vl a(n);
        in(a);
        vl b(n * 3);
        fore(i, 3 * n){
            b[i] = a[i % n];
        }
        vl pref(3 * n + 1, 0);
        fore(i, 3 * n){
            pref[i + 1] = pref[i] + b[i];
        }
        ll res = 0;
        fore(i, n){
            int pos = i + n;
            ll izq = pref[pos] - pref[pos - d];
            ll der = pref[pos + d + 1] - pref[pos + 1];
            ll vista = izq + der;
            ll coef = 2LL * d * a[i] - vista;
            if(coef > 0){
                res += coef;
            }
        }
        cout << res << endl;
    }
}
