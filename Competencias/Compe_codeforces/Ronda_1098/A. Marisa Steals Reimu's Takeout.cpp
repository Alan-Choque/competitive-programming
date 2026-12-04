/**
 * Author: Alan Choque / lounger
 * Task: A. Marisa Steals Reimu's Takeout
 * Date: 5/16/2026 10:52:27 AM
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
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        int c0 = 0, c1 = 0, c2 = 0;
        for (int i = 0; i < n; ++i) {
            int w;
            cin >> w;
            if (w == 0) c0++;
            else if (w == 1) c1++;
            else if (w == 2) c2++;
        }
        int res = c0;
        int pairs = min(c1, c2);
        res += pairs;
        c1 -= pairs;
        c2 -= pairs;
        res += c1 / 3;
        res += c2 / 3;
        cout << res << "\n";
    }
}
