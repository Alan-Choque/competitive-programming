/**
 * Author: Alan Choque / lounger
 * Task: A. I_love_%username%
 * Date: 3/8/2026 5:24:27 PM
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
    vi a(t);
    in(a);
    int max = a[0], res = 0, min = a[0];
    for(int i = 1; i < t; i++){
        if(a[i] > max){
            res++;
            max = a[i];
        }else if(a[i] < min){
            res++;
            min = a[i];
        }
    }
    cout << res << endl;
}
