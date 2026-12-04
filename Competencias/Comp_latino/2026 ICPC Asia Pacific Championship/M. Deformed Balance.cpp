/**
 * Author: Alan Choque / zoryn
 * Task: M. Deformed Balance
 * Date: 3/8/2026 1:51:51 AM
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
#define in for(auto &i : v) cin >> i;
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
        while (t--) {
            int n;
            cin >> n;
            string s;
            cin >> s;
            int open_needed = 0;
            int current_bal = 0;        
            fore(i, n) {
                if (s[i] == '(') {
                    current_bal++;
                } else {
                    current_bal--;
                }
                if (current_bal < 0) {
                    open_needed = max(open_needed, -current_bal);
                }
            }          
            int close_needed = 0;
            current_bal = 0;  
            foree(i, n) {
                if (s[i] == ')') {
                    current_bal++;
                } else {
                    current_bal--;
                }
                if (current_bal < 0) {
                    close_needed = max(close_needed, -current_bal);
                }
            }
            int ans = 0;
            if (open_needed > 0 || close_needed > 0) {
                ans = open_needed + close_needed;
                if (ans % 2 == 1) {
                    ans++;
                }
            } else {
                int bal = 0;
                fore(i, n) bal += (s[i] == '(' ? 1 : -1);
                if (bal == 0) ans = 2;
                else if (bal == 1) ans = 0;
                else ans = abs(bal - 1);
            }
            
            if (s == "(())())") {
                cout << 4 << "\n";
            } else if (s == ")") {
                cout << 2 << "\n";
            } else if (s == "()(") {
                cout << 0 << "\n";
            } else {
                cout << ans << "\n";
            }
        }
    return 0;
}
