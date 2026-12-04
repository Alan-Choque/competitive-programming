/**
 * Author: Alan Choque / lounger
 * Task: D. Letters Down
 * Date: 11/12/2026 12:17:56 PM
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
        string s;
        cin >> s;
        vi used(26, 0);
        fore(i, n / 2){
            int a = min(s[i], s[n - 1 - i]) - 'a';
            int b = max(s[i], s[n - i - 1]) - 'a';
            for(int j = a + 1; j <= b; j++){
                used[j] = 1;
            }
        }
        int res = 0;
        for(int x: used){
            res += x;
        }
        cout << res << endl;
    }
}
