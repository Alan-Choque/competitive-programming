/**
 * Author: Alan Choque / lounger
 * Task: V. Codeforces Subsequences
 * Date: 7/9/2026 5:15:19 PM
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
    ll k;
    cin >> k;
    string s = "codeforces";
    vi a(10, 1);
    ll prod = 1;
    int i = 0;
    while(prod < k){
        prod /= a[i];
        a[i]++;
        prod *= a[i];
        i = (i + 1) % 10;
    }
    fore(i, 10){
        fore(j, a[i]){
            cout << s[i];
        }
    }
    cout << endl;
}
