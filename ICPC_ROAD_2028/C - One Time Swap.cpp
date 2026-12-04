/**
 * Author: Alan Choque / lounger
 * Task: C - One Time Swap
 * Date: 9/28/2026 11:15:22 AM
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
#define SIZE(v) (ll)v.size()

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s;
    cin >> s;
    vl cnt(26);
    for(char c : s){
        cnt[c - 'a']++;
    }
    ll res = SIZE(s)*(SIZE(s) - 1) / 2;
    bool rep = false;
    for(ll x : cnt){
        res -= x * (x - 1) / 2;
        if(x >= 2){
            rep = true;
        }
    }
    if(rep) res++;
    cout << res << '\n';
}
