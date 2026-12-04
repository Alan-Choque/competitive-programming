/**
 * Author: Alan Choque / lounger
 * Task: N. Balanced Shuffle (Easy)
 * Date: 9/3/2026 7:29:03 PM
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
    string s;
    cin >> s;
    vector<pair<int, int>> prefix(SIZE(s));
    prefix[0] = {0, 0};
    for(int i = 1; i < SIZE(s); i++){
        prefix[i] = {prefix[i - 1].ff + (s[i - 1] == '(' ? 1 : -1), i};  
    }
    sort(all(prefix), [](const pair<int, int> a, pair<int, int>b){
            if(a.ff != b.ff) return a.ff < b.ff;
            return a.ss > b.ss;
            });
    for(auto [v, p] : prefix){
        cout << s[p];
    }
    cout << endl;
}
