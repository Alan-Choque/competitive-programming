/**
 * Author: Alan Choque / zoryn
 * Task: F. The 67th Tree Problem
 * Date: 4/4/2026 10:52:37 AM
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
        int x, y;
        cin >> x >> y;
        int n = x + y;
        if(x > y || (n%2==0 && x == 0)){
            cout << "NO\n";
            continue;
        }
        cout << "YES\n";
        int dm, le;
        if(n % 2 == 0){
            dm = x - 1;
            le = y - x + 1;
        }else{
            dm = x;
            le = y - 1 - x;
        }
        int sig = 2;
        fore(i , le){
            cout << 1 << " " << sig << endl;
            sig++;
        }
        fore(i, dm){
            cout << 1 << " " << sig << endl;
            cout << sig << " " << sig + 1 << endl;
            sig += 2;
        }
    }
    return 0;
}
