/**
 * Author: Alan Choque / lounger
 * Task: M. Minimum Parking Cost
 * Date: 7/8/2026 5:03:18 PM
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
    vi d(n);
    vector<double> p(n);
    in(d);
    in(p);
    double l = 0, r = 1e18;
    for(int i = 0; i < 100; i++){
        double mid = (l + r) / 2.0;
        double x = mid;
        foree(i, n){
            double seguir = x + 1.0;
            double estacionarse = d[i];
            x = p[i] * min(seguir, estacionarse) + (1.0 - p[i]) * seguir;
        }
        if(x > mid){
            l = mid;
        }else{
            r = mid;
        }
    }
    cout << fixed << setprecision(10) << r << endl;
}
