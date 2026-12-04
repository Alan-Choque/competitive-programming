/**
 * Author: Alan Choque / lounger
 * Task: D. Word
 * Date: 9/3/2026 11:16:08 AM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <cctype>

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
    int m = 0, n = 0;
    for(char c : s){
        if(islower(c)){
            n++;
        }else{
            m++;
        }
    }
    if(m > n) {
        transform(all(s), s.begin(), ::toupper);
        cout << s << endl;
    }else{
        transform(all(s), s.begin(), ::tolower);
        cout << s << endl;
    }
}
