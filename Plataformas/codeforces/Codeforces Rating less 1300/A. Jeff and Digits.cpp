/**
 * Author: Alan Choque / lounger
 * Task: A. Jeff and Digits
 * Date: 3/10/2026 10:55:40 AM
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
#define in for(auto &i : v) cin >> i;
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    int ceros=0, cinco = 0, mejor;
    string res;
    while(t--){
        int x;
        cin >> x;
        if(x == 0) ceros++;
        else cinco++;
        if(cinco % 9 == 0) mejor = cinco;
    }
    if(mejor % 9 == 0 && mejor >= 9 && ceros >= 1){
        res = string(mejor, '5') + string(ceros, '0');
        cout << res << endl;
    }else if(ceros >= 1){
        cout << 0 << endl;
    }else{
        cout << "-1\n"; 
    }
    return 0;
}
