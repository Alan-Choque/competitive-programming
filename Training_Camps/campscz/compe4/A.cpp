/**
 * Author: Alan Choque / lounger
 * Task: A - Subrectangle Guess
 * Date: 5/28/2026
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
        int n, m;
        cin >> n >> m;
        int maxi = -1;
        int x = 0, y = 0;
        fore(i, n){
            fore(j, m){
                int a;
                cin >> a;
                if(a > maxi){
                    maxi = a;
                    x = i;
                    y = j;
                }
            }
        }
        int res = 0;
        res = max(res, (x + 1) * (y + 1));
        res = max(res, (x + 1) * (m - y));
        res = max(res, (n - x) * (y + 1));
        res = max(res, (n - x) * (m - y));
        cout << res << endl;
    }
    return 0;
}
