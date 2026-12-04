/**
 * Author: Alan Choque / lounger
 * Task: E. Create Your Own Nim Game
 * Date: 7/14/2026 3:11:03 PM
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

const ll MOD = 1e9 + 7;
const int MAXN = 100;
const int MAXX = 128;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    vvl dp(MAXN + 1, vl(MAXX, 0));
    dp[0][0] = 1;
    for(int suma = 0 ; suma < MAXN; suma++){
        for(int xr = 0; xr < MAXX; xr++){
            if(dp[suma][xr] == 0) continue;
            for(int i = 1; i + suma <= MAXN; i++){
                ll nuevoSum = suma + i;
                ll nuevoXr = xr ^ i;
                dp[nuevoSum][nuevoXr] += dp[suma][xr];
                if(dp[nuevoSum][nuevoXr] >= MOD){
                    dp[nuevoSum][nuevoXr] -= MOD;
                }
            }
        }
    }
    vl res(MAXN + 1, 0);
    for(int i = 1; i <= MAXN; i++){
        for(int xr = 1; xr < MAXX; xr++){
            res[i] += dp[i][xr];
            if(res[i] >= MOD){
                res[i] -= MOD;
            }
        }
    }
    while(t--){
        int n;
        cin >> n;
        cout << res[n] << endl;
    }
}
