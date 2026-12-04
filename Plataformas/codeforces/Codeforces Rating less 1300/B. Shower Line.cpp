/**
 * Author: Alan Choque / lounger
 * Task: B. Shower Line
 * Date: 3/28/2026 3:50:03 PM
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
    vvi g(5, vi(5));
    for(int i = 0; i < 5; i ++){
        for(int j = 0 ; j < 5; j++){
            cin >> g[i][j];
        }
    }
    vi p = {0,1,2,3,4};
    ll mejor = 0;
    do{
        ll actual = 0;
        actual += (g[p[0]][p[1]] + g[p[1]][p[0]]) + (g[p[1]][p[2]] + g[p[2]][p[1]]) +2 * (g[p[2]][p[3]] + g[p[3]][p[2]]) +2 * (g[p[3]][p[4]] + g[p[4]][p[3]]);
        mejor = max(mejor, actual);
    }while(next_permutation(all(p)));
    cout << mejor << endl;
}
