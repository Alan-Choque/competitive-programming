/**
 * Author: Alan Choque / lounger
 * Task: Array Description
 * Date: 7/11/2026 11:20:16 PM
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

const int MOD = 1e9 + 7;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    vi a(n);
    in(a);
    vvi dp(n, vi(m + 2, 0));
    if(a[0] == 0){
        for(int v = 1; v <= m; v++){
            dp[0][v] = 1;
        }
    }else{
        dp[0][a[0]] = 1;
    }
    for(int i = 1; i < n; i++){
        for(int v = 1; v <= m; v++){
            if(a[i] == 0 || a[i] == v){
                dp[i][v] = dp[i - 1][v - 1];
                dp[i][v] += dp[i - 1][v];
                if(dp[i][v] >= MOD){
                    dp[i][v]  -= MOD;   
                } 
                dp[i][v] += dp[i - 1][v + 1];
                if(dp[i][v] >= MOD){
                    dp[i][v] -= MOD;
                }
            }
        }
    }
    ll res = 0;
    for(int v = 1; v <= m; v++){
        res += dp[n - 1][v];
        if(res >= MOD){
            res -= MOD;
        }
    }
    cout << res << endl;
}
