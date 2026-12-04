/**
 * Author: Alan Choque / lounger
 * Task: A. Football
 * Date: 3/13/2026 9:46:08 PM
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
#define SIZE(v) (int)v.size();

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s;
    cin >> s;
    int c1 = 0, c0 = 0;
    fore(i, (int)s.length()){
        if(s[i] == '1'){
            c1++;
            c0 = 0;
            if(c1 == 7) {cout << "YES\n"; return 0;}
        }else{
            c0++;
            c1 = 0;
            if(c0 == 7) {cout << "YES\n"; return 0;}
        }
    }
    cout << "NO\n";
}
