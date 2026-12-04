/**
 * Author: Alan Choque / lounger
 * Task: P. Given Length and Sum of Digits...
 * Date: 7/9/2026 4:39:12 PM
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
    int m, s;
    cin >> m >> s;
    if(s > 9 * m){
        cout << -1 << ' ' << -1 << endl;
        return 0;
    }
    if(s == 0){
        if(m == 1){
            cout << 0 << " " << 0 << endl;
        }else{
            cout << -1 << " " << -1 << endl;
        }
        return 0;
    }
    string mn(m, '0');
    string mx(m, '0');
    int sum = s;
    fore(i, m){
        int d = min(9, sum);
        mx[i] = char('0' + d);
        sum -= d;
    }
    mn[0] = '1';
    sum = s- 1;
    for(int i = m - 1; i >= 1; i--){
        int d = min(9, sum);
        mn[i] = char('0' + d);
        sum -= d;
    }
    mn[0] = char(mn[0] + sum);
    cout << mn << " " << mx << endl;
}
