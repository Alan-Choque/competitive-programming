/**
 * Author: Alan Choque / lounger
 * Task: Factorial
 * Date: 7/21/2026 7:43:59 PM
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

vl a(50000);
const int MOD = 1e9 + 7;
vl factorial(11);
void fac(){
    factorial[0] = 1;
    for(int i = 1; i <= 10; i++){
        factorial[i] = (factorial[i - 1] * i)  %MOD;

    }
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n;
    cin >> n;
    fac();
    ll res = 0;
    for(int i = 9; i >= 0; i--){
        while(n >= factorial[i]){
            res++;
            n -= factorial[i];
        }
    }
    cout << res << endl;
    
}
