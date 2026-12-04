/**
 * Author: Alan Choque / lounger
 * Task: F. Forms of Forming Teams
 * Date: 7/8/2026 4:03:28 PM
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

const ll MOD = 998244353;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    vi pos(n + 1);
    for(int i = 1; i <= n; i++){
        int x;
        cin>> x;
        pos[x] = i;
    }
    ll res = 0;
    vl pot(n + 1, 1);
    for(int i = 1; i <= n; i++){
        pot[i] = pot[i - 1] * 2 % MOD;
    }
    fore(i, n){
        int m = n - i;
        vi nt(m + 1, 0);
        vi est(m + 1, 0);
        for(int j = 1; j <= m; j++){
            int x = pos[j] - i;
            if(x >= 1 && x <= m){
                nt[j] = x;
            }
        }
        int ci = 0;
        for(int j = 1; j <= m; j++){
            if(est[j]) continue;
            int u = j;
            while(u != 0 && est[u] == 0){
                est[u] = j;
                u = nt[u];
            }
            if(u != 0 && est[u] == j){
                ci++;
            }
            u = j;
            while(u != 0 && est[u] == j){
                est[u] = -1;
                u = nt[u];
            }
        }
        res = (res + pot[ci] - 1 + MOD) % MOD;
    }
    cout << res << endl;
}
