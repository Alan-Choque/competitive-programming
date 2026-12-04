/**
 * Author: Alan Choque / lounger
 * Task: B. Big Segment
 * Date: 3/29/2026 4:46:53 PM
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
    vii a(n);
    for(int i = 0; i < n; i++){
        cin >> a[i].ff >> a[i].ss;
    }
    auto it = min_element(all(a), [](auto &a, auto &b){
                if(a.ff != b.ff){
                    return a.ff < b.ff;
                }
                return a.ss > b.ss;
            });
    int res = 0, c = 0;
    for(int i = 1; i < n; i++){
        if(a[i].ff == it->ff && a[i].ss == it->ss){
            res = i;
            c++;
        }else{
            if(a[i].ss > it->ss){
                cout << -1 << endl;
                return 0;
            }
        }
    }
    if(c >= 1){
        cout << res + 1 << endl;
    }else{
        cout << -1 << endl;
    }
}
