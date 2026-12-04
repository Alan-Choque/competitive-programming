/**
 * Author: Alan Choque / lounger
 * Task: E. javelins
 * Date: 7/17/2026 3:15:26 PM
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
    int n;
    ll B;
    cin >> n >> B;
    vl a(n), b(n);
    in(a); in(b);
    vll v(n);
    fore(i, n){
        v[i] = {b[i], a[i]};
    }
    sort(rall(v));
    const ll INF = 4e18;
    vl dp(n + 1, INF);
    dp[0] = 0;
    int maxi = 0;
    fore(i, n){
        ll bi = v[i].ff;
        ll ai = v[i].ss;
        for(int j = i; j >= 0; j--){
            if(dp[j] == INF){
                continue;
            }
            ll nuevo = dp[j] + ai + 1LL * j * bi;
            dp[j + 1] = min(dp[j + 1] , nuevo);
            if(dp[j + 1] <= B){
                maxi = max(maxi, j + 1);
            }
        }
    }
    cout << maxi << " " << dp[maxi] << endl;
}
