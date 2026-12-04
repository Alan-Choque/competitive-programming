/**
 * Author: Alan Choque / lounger
 * Task: F - Ninos en la Fiesta
 * Date: 5/30/2026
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

int f(string s, int m){
    int res = 0;
    for(auto c : s){
        res = (res * 10 + (c - '0')) % m;
    }
    return res;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while(t--){
        string n;
        cin >> n;
        vi res;
        for(int k = 2; k <= 6; k++){
            if(f(n, k) == 0){
                res.pb(k);
            }
        }
        if(res.empty()){
            cout << -1 << endl;
        }else{
            fore(i, SIZE(res)){
                if(i) cout << " ";
                cout << res[i];
            }
            cout << endl;
        }
    }
    return 0;
}
