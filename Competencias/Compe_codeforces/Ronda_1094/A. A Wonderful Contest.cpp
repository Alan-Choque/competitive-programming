/**
 * Author: Alan Choque / zoryn
 * Task: A. A Wonderful Contest
 * Date: 4/25/2026 10:41:39 AM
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
        vi a(n);
        in(a);
        int lim = 100*n;
        vi dp(lim + 1,0);
        dp[0] = 1;
        int suma = 0;
        fore(i,n){
            vi ndp(lim + 1, 0);
            int val = 100 / a[i];
            for(int s = 0; s <= suma; s++){
                if(!dp[s]) continue;
                for(int x = 0; x <= a[i]; x++){
                    ndp[s + x * val] = 1;
                }
            }
            suma += 100;
            dp = ndp;
        }
        bool ok = true;
        for(int s = 0; s <= lim; s++){
            if(!dp[s]){
                ok = false;
                break;
            }
        }
        cout << (ok ? "Yes" : "No") << '\n';
    }
}
