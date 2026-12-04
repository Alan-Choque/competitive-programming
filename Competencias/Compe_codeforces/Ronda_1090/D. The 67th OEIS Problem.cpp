/**
 * Author: Alan Choque / zoryn
 * Task: D. The 67th OEIS Problem
 * Date: 4/4/2026 10:45:31 AM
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
    vl primos;
    vector<bool> espri(200000, true);
    for (ll p = 2; p < 200000; p++) {
        if (espri[p]) {
            primos.push_back(p);
            for (ll i = p * p; i < 200000; i += p)
                espri[i] = false;
        }
    }
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        fore(i , n){
            cout << primos[i] * primos[i + 1] << " ";
        }
        cout << endl;
    }
}
