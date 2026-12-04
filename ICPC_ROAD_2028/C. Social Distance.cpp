/**
 * Author: Alan Choque / lounger
 * Task: C. Social Distance
 * Date: 10/12/2026 10:36:15 AM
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
        int n, k;
        cin >> n >> k;
        string s;
        cin >> s;
        vi pos;
        fore(i, n){
            if(s[i] == '1') pos.pb(i);
        }
        if(pos.empty()){
            cout << (n + k) / (k + 1) << '\n';
            continue;
        }
        ll res = 0;
        res += pos[0] / (k + 1);
        res += (n - 1 - pos.back()) / (k + 1);
        for(int i = 0; i + 1 < SIZE(pos); i++){
            int L = pos[i + 1] - pos[i] - 1;
            res += (L - k) / (k + 1);
        }
        cout << res << '\n';
    }
}
