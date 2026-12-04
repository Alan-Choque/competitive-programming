/**
 * Author: Alan Choque / lounger
 * Task: I. Odd and Even Queries
 * Date: 7/14/2026 3:31:23 PM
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

const int MAXN = 100000;
const int MOD = 1e9 + 7;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    vl pot(MAXN + 1, 0);
    pot[0] = 1;
    for(int i = 1; i <= MAXN; i++){
        pot[i] = pot[i - 1] * 2 % MOD;
    }
    while(t--){
        int n, q;
        cin >> n >> q;
        vl pref(n + 1, 0);
        for(int i = 1; i <= n;i++){
            int x;
            cin >> x;
            pref[i] = pref[i - 1] + (x % 2);
        }
        while(q--){
            int l, r, type;
            cin >> l >> r >> type;
            int len = r - l + 1;
            int ood = pref[r] - pref[l - 1];
            if(type == 1){
                cout << (pot[ood] - 1 + MOD) % MOD << endl;
            }else{
                cout << (pot[len] - pot[ood] + MOD) % MOD << endl;
            }
        }
    }
}
