/**
 * Author: Alan Choque / lounger
 * Task: D. Non-zero Segments
 * Date: 10/12/2026 11:20:27 AM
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
    vl a(n);
    in(a);
    set<ll> s;
    s.insert(0);
    ll res = 0;
    ll pref = 0;
    for(int i = 0; i < n; i++){
        if(s.count(pref + a[i])){
            res++;
            s.clear();
            s.insert(pref);
        }
        pref += a[i];
        s.insert(pref);
    }
    cout << res ;
    cout << '\n';
}
