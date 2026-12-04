/**
 * Author: Alan Choque / lounger
 * Task: B. Xenia and Ringroad
 * Date: 3/10/2026 11:26:01 AM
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
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, m;
    cin >> n >> m;
    vl a(m + 1);
    for(auto& i : a) cin >> i;
    ll res = 0;
    ll pos = 1;
    for(int i  = 0; i < m; i++){
        int des = a[i];
        if(des >= pos){
            res += des - pos;
        }else{
            res += n - pos + des;
        }
        pos = des;
    }
    cout << res << endl;
}
