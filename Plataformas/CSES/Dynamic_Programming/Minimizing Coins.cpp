/**
 * Author: Alan Choque / lounger
 * Task: Minimizing Coins
 * Date: 7/2/2026 1:23:43 AM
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

const int INF = 1e9;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, x;
    cin >> n >> x;
    vi monedas(n);
    in(monedas);
    vi dp(x + 1, INF);
    dp[0] = 0;
    for(int i = 1; i <= x; i++){
        for(int c : monedas){
            if(i - c >= 0 && dp[i - c] != INF){
                dp[i] = min(dp[i],  dp[i - c] + 1);
            }
        }
    }
    cout << (dp[x] != INF ? dp[x] : -1 )<< endl;
}

