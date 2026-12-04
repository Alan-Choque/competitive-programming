/**
 * Author: Alan Choque / lounger
 * Task: A. Cupboards
 * Date: 05/03/2026 08:44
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
    int uno1 = 0, uno2 = 0, cero1 = 0, cero2 = 0;
    int res = 0;
    while(t--){
        int a, b;
        cin >> a >> b;
        if(a) uno1++;
        else cero1++;
        if(b) uno2++;
        else cero2++;
    }
    res = (min(uno1, cero1) + min(uno2, cero2));
    cout << res << endl;
}
