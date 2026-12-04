/**
 * Author: Alan Choque / lounger
 * Task: A. Who Watches the Watchpig?
 * Date: 7/16/2026 10:55:14 AM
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
        int n, k;
        cin >> n >> k;
        string s = "";
        fore(i, n){
            char c;
            cin >> c;
            s += c;
        }
        int aptoR = 0, aptoL = 0, noAptoR = 0, noAptoL = 0;
        bool ok = false;
        if(n < 2 * k){
            cout << -1 << endl;
            continue;
        }
        for(int i =0 ; i< k; i++){
            if(s[i] == 'R'){
                aptoR++;
            }else{
                noAptoR++;
            }
        }
        for(int i = n-1; i >= n - k; i--){
            if(s[i] == 'L'){
                aptoL++;
            }else{
                noAptoL++;
            }
        }
        cout << noAptoR + noAptoL << endl;
    }
}
