/**
 * Author: Alan Choque / lounger
 * Task: F. Apartments
 * Date: 7/9/2026 3:16:03 PM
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
    ll n, m, k;
    cin >> n >> m >>k;
    vector<ll> a(n), b(m);
    fore(i, n){
        cin >> a[i];
    }
    fore(i, m){
        cin >> b[i];
    }
    ll c = 0, i = 0, j = 0;
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    while(i < n && j < m){
        if(b[j] < a[i] - k) j++;
        else if(b[j] > a[i] + k) i++;
        else{
            c++; i++; j++;
        }
    }
    cout << c << endl;
    
}

