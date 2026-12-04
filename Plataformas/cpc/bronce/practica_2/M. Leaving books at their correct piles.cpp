/**
 * Author: Alan Choque / lounger
 * Task: M. Leaving books at their correct piles
 * Date: 9/3/2026 6:59:50 PM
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
    if(n == 1 || n >= 3){
        cout << "S\n";
        return 0;
    }
    vvi g(n);
    fore(i, n){
        int k;
        cin >> k;
        fore(j, k){
            int x;
            cin >> x;
            g[i].pb(x);
        }
    }
    bool ok = true, vds = false;
    for(int x : g[0]){
        if(x == 2) vds = true;
        else if(vds) ok = false;
    }
    for(int i = SIZE(g[1]) - 1; i >= 0; i--){
        int x = g[1][i];
        if(x == 2) vds = true;
        else if(vds) ok = false;
    }
    if(ok){
        cout << "S\n";
    }else{
        cout << "N\n";
    }
}
