/**
 * Author: Alan Choque / lounger
 * Task: H - Pathless
 * Date: 10/16/2026 5:30:18 PM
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
    int t;
    cin >> t;
    while(t--){
        int n, s, sum = 0, c[3] = {};
        cin >> n >> s;
        for(int i = 0; i < n; i++){
            int x;
            cin >> x;
            c[x]++;
            sum += x;
        }
        if(s >= sum && s != sum + 1){
            cout << -1 << "\n";
            continue;
        }
        for(int x : {0, 2, 1}){
            for(int i = 0; i < c[x]; i++) cout << x << " ";
        }
        cout << "\n";
    }
    return 0;
}
