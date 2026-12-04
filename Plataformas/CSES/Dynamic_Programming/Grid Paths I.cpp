/**
 * Author: Alan Choque / lounger
 * Task: Grid Paths I
 * Date: 7/4/2026 9:42:56 PM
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
    int n;
    cin >> n;
    vector<string> g(n);
    in(g);
    vvi dp(n, vi (n, 0));
    if(g[0][0] == '.'){
        dp[0][0] = 1;
    }
    fore(i, n){
        fore(j, n){
            if(g[i][j] == '*') continue;
            if(i > 0){
                dp[i][j] += dp[i - 1][j];
                dp[i][j] %= MOD;
            }
            if(j > 0){
                dp[i][j] += dp[i][j - 1];
                dp[i][j] %= MOD;
            }
        }
    }
    cout << dp[n - 1][n - 1] << '\n';
    out(g);
}
