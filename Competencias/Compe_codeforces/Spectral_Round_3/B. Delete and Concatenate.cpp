/**
 * Author: Alan Choque / lounger
 * Task: B. Delete and Concatenate
 * Date: 7/16/2026 11:16:37 AM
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
        ll c;
        cin >> n>> c;
        vl a(n);
        fore(i, n){
            cin >> a[i];
        }
        reverse(all(a));
        vvl ar(n, vl(n, (ll)-1e18));
        vvl dp(n, vl(n, 0));
        fore(i, n){
            ar[i][i] = a[i] - c;
            dp[i][i] = max(0LL, a[i] - c);
        }
        for(int i = 2; i <= n; i++){
            for(int j = 0; j <= n - i; j++){
                int k = j + i - 1;
                for(int cp = 1; cp < k; cp++){
                    ar[j][k] = max(ar[j][k], ar[j][cp] + ar[cp  + 1][k]);
                }
                if(i == 2){
                    ar[j][k] = max(ar[j][k], max(a[j], a[k] - c));
                }else{
                    ar[j][k] = max(ar[j][k], ar[j + 1][k - 1] + max(a[j], a[k] - c));
                }
                dp[j][k] = max(dp[j + 1][k], dp[j][k - 1]);
                for(int cp = j; cp < k; cp++){
                    dp[j][k] = max(dp[j][k], dp[j][cp] + dp[cp + 1][k]);
                }
                dp[j][k] = max(dp[j][k], ar[j][k]);
            }
        }
        cout << dp[0][n - 1] << endl;
    }
}
