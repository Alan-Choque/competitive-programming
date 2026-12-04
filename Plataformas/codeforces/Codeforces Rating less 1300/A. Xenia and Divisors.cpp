/**
 * Author: Alan Choque / lounger
 * Task: A. Xenia and Divisors
 * Date: 3/28/2026 7:22:47 PM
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
    int n;
    cin >> n;
    vi a(8, 0);
    for(int i = 1; i <= n; i++){
        int x;
        cin >> x;
        a[x]++;
        if(x == 5 || x == 7){
            cout << -1 << endl;
            return 0;
        }
    }
    int con126 = 0, con124 = 0, con136 = 0;
    while(a[1] && a[2] && a[4]){
        con124++;
        a[1]--; a[2]--; a[4]--;
    }
    while(a[1] && a[2] && a[6]){
        con126++;
        a[1]--; a[2]--; a[6]--;
    }
    while(a[1] && a[3] && a[6]){
        con136++;
        a[1]--; a[3]--; a[6]--;
    }
    if(a[1] || a[2] || a[3] || a[4] || a[6]) {cout <<-1 << endl; return 0;}
    while(con124--) cout << "1 2 4\n";
    while(con126--) cout << "1 2 6\n";
    while(con136--) cout << "1 3 6\n";
    return 0;
}
