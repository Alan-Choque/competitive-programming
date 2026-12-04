/**
 * Author: Alan Choque / lounger
 * Task: A. Flipping Game
 * Date: 6/4/2026 4:28:22 PM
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
    vi a(n);
    vi b(n);
    int unos = 0;
    for(int i = 0; i < n; i++){
        cin >> a[i];
        if(a[i] == 0) b[i] = 1;
        else {b[i] = -1; unos++;}
    }
    int cur = b[0];
    int mejor = b[0];
    for(int i = 1; i < n; i++){
        cur = max(b[i], cur + b[i]);
        mejor = max(mejor, cur);
    }
    cout << mejor + unos << '\n';
}
