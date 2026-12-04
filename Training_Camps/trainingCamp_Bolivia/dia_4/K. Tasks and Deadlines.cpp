/**
 * Author: Alan Choque / lounger
 * Task: K. Tasks and Deadlines
 * Date: 7/9/2026 3:39:45 PM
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
    cin >> n;
    vll v(n);
    fore(i, n){
        int a, d;
        cin >> a >> d;
        v[i] = {a, d};
    }
    sort(all(v));
    ll res = 0;
    ll tiempo = 0;
    for(auto [a, d] : v){
        tiempo += a;
        res += d - tiempo;
    }
    cout << res << endl;
}
