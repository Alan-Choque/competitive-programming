/**
 * Author: Alan Choque / zoryn
 * Task: K. Time Display Stickers
 * Date: 3/7/2026 9:51:47 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <new>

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
#define in for(auto &i : v) cin >> i;
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  


bool bueno(int k, const vector<int>& cnt, int n){
    if(4 * k > n) return false;
    int c0 = cnt[0];
    int c1 = cnt[1];
    int low = 0;
    for(int d = 0; d <= 5; d++) low += cnt[d];
    int l = max(0,k - c0);
    int r = min({k, c1, c0 + c1 - k, low - 2 * k});
    return l <= r;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n;
        string s;
        cin >> n >> s;
        vector<int> cnt(10, 0);
        for(char c : s) cnt[c  - '0']++;
        int l = 0, r = n /4, res = 0;
        while(l <= r){
            int m = (l + r) / 2;
            if(bueno(m, cnt, n)){
                res = m;
                l = m + 1;
            }else{
                r = m - 1;
            }
        }
        cout << res << endl;
    }
}
