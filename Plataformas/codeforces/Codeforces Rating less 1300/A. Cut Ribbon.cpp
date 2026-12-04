/**
 * Author: Alan Choque / lounger
 * Task: A. Cut Ribbon
 * Date: 6/2/2026 3:28:01 PM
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

/* dp recursivo
int dp(int large){
    if(largo == 0) return 0;
    if(largo < 0) return -lim;
    if(dp[largp] != -1) return dp[largo];
    int opA = dp(large - a);
    int opB = dp(large - b);
    int opC = dp(large - c);
    return dp[largop] = 1 + max({opA, opB, opC});
}*/

// dp iterativo
const int lim =1000007;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, a, b ,c;
    cin >> n >> a >> b >> c;
    vi dp(n + 1, -1);
    dp[0] = 0;
    for(int i = 1; i <= n; i++){
        dp[i] = 1 + max({(i - a < 0 ? -lim : dp[i - a]), (i - b < 0 ? -lim : dp[i - b]), (i - c < 0 ? -lim : dp[i - c])});
    }
    cout << dp[n] << endl;
}

