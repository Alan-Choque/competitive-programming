/**
 * Author: Alan Choque / lounger
 * Task: B. Palindrome, Twelve and Two Terms
 * Date: 6/7/2026 10:42:00 AM
 * "Code beyond limits, Road to World Finals."
 */
#include <algorithm>
#include<bits/stdc++.h>
#include <string>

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
    bool ok = false;
    vl p = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 22, 11};
    while(t--){
        ll n;
        cin >> n;
        ll a = p[n % 12];
        if(a <= n){
            cout << a << " " << n - a << endl;
        }else{
            cout << -1 << endl;
        }
    }
}
