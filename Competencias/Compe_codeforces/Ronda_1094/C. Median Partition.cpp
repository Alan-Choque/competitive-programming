/**
 * Author: Alan Choque / zoryn
 * Task: C. Median Partition
 * Date: 4/25/2026 10:48:23 AM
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
        vi a(n + 1), ord;
        for(int i = 1; i <= n; i++){
            cin >> a[i];
            ord.pb(a[i]);
        }
        sort(all(ord));
        int med = ord[n/2];
        vi pref(n + 1, 0), cer(n + 1, 0);
        for(int i = 1; i <= n; i++){
            int val = 0;
            if(a[i] > med) val =1;
            else if(a[i] < med) val = -1;
            pref[i] = pref[i - 1] + val;
            cer[i] = cer[i - 1] + (a[i] == med);
        }
        vi dp(n + 1, -1e9);
        dp[0] = 0;
        for (int r = 1; r <= n; r++) {
            for (int l = 0; l < r; l++) {
                if ((r - l) % 2 == 0) continue;
                int suma = pref[r] - pref[l];
                int cnt = cer[r] - cer[l];
                if (abs(suma) < cnt) {
                    dp[r] = max(dp[r], dp[l] + 1);
                }
            }
        }
        cout << dp[n] << "\n";
    }
}
