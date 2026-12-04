/**
 * Author: Alan Choque / lounger
 * Task: T. Remove the Substring (hard version)
 * Date: 7/9/2026 6:35:16 PM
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
    string s, t;
    cin >> s >> t;
    int n = SIZE(s);
    int m = SIZE(t);
    vl l(m), r(m);
    int j = 0;
    for(int i = 0; i < n && j < m; i++){
        if(s[i] == t[j]){
            l[j] = i;
            j++;
        }
    }
    j = m - 1;
    for(int i = n - 1; i >= 0 && j >= 0; i--){
        if(s[i] == t[j]){
            r[j] = i;
            j--;
        }
    }
    ll res = max(r[0], n - l[m - 1] - 1);
    for(int i = 0; i + 1 < m; i++){
        res = max(res, r[i + 1] - l[i] - 1);
    }
    cout << res << endl;
}
