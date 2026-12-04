/**
 * Author: Alan Choque / lounger
 * Task: G. Beautiful People
 * Date: 7/6/2026 3:27:24 PM
 * "Code beyond limits, Road to World Finals."
 */
#include <algorithm>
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
#define out(v) for(auto &i : v) cout << i + 1 << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  
#define SIZE(v) (int)v.size()

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("people.in", "r", stdin);
    freopen("people.out", "w", stdout);
    int n;
    cin >> n;
    vector<array<int, 3>> a(n);
    fore(i, n){
        cin >> a[i][0] >> a[i][1];
        a[i][2] = i;
    }
    sort(all(a), [&](array<int, 3> &a, array<int, 3> &b){
            if(a[0] == b[0]){
                return a[1] > b[1];
            }
            return a[0] < b[0];
            });
    vi dp;
    vi pos;
    vi p(n, - 1);
    for(int i = 0; i < n; i++){
        int v = a[i][1];
        auto it = lower_bound(all(dp), v);
        int j = it - dp.begin();
        if(it == dp.end()){
            dp.pb(v);
            pos.pb(i);
        }else{
            *it = v;
            pos[j] = i;
        }
        if(j > 0){
            p[i] = pos[j - 1];
        }
    }
    vi idx;
    int cur = pos.back();
    while(cur != -1){
        idx.pb(a[cur][2]);
        cur = p[cur];
    }
    sort(all(idx));
    cout << SIZE(idx) << endl;
    out(idx);
}
