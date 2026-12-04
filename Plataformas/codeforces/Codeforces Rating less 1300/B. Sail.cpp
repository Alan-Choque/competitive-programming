/**
 * Author: Alan Choque / lounger
 * Task: B. Sail
 * Date: 3/27/2026 3:40:48 PM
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
    int t, x1, y1, x2, y2;
    cin >> t >> x1 >> y1 >> x2 >> y2;
    string st;
    cin >> st;
    int e = 0, s = 0, n = 0, w = 0;
    if(x1 > x2) w = x1 - x2;
    else e = x2 - x1;
    if(y1 > y2) s = y1 - y2;
    else n = y2 - y1;
    fore(i, t){
        if(st[i] == 'E') e--;
        else if(st[i] == 'S') s--;
        else if(st[i] == 'N') n--;
        else w--;
        if(s <= 0 && w <= 0 && n <= 0 && e <= 0){
            cout << i + 1 << endl;
            return 0;
        }
    }
    cout << -1 << endl;
    return 0;
}
