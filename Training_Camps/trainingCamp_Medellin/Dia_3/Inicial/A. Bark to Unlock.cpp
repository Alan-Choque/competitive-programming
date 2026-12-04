/**
 * Author: Alan Choque / lounger
 * Task: A. Bark to Unlock
 * Date: 7/2/2026 5:58:52 PM
 * "Code beyond limits, Road to World Finals."
 */
#include <algorithm>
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
    string s;
    cin >> s;
    int n;
    cin >> n;
    set<string> p;
    bool iniP = false, finalP = false, iniS = false, finalS = false;
    fore(i, n){
        string x;
        cin >> x;
        string x2 = x;
        reverse(all(x2));
        if(x2 == s){
            cout << "YES\n";
            return 0;
        }
        p.insert(x);
        if(x[1] == s[0]) finalP = true;
        else if(x[0] == s[1]) iniS = true;
    }
    if((iniS && finalP) || (p.count(s))) cout << "YES\n";
    else cout << "NO\n";
    
}
