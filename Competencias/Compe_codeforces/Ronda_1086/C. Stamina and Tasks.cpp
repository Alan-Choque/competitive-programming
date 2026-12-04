/**
 * Author: Alan Choque / zoryn
 * Task: C. Stamina and Tasks
 * Date: 3/14/2026 11:23:11 AM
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
        double res = 0;
        int n;
        cin >> n;
        vector<pair<double, double>> a(n);
        fore(i, n){
            cin >> a[i].ff >> a[i].ss;
        }
        foree(i, n){
            double c = a[i].ff;
            double p = a[i].ss;
            double S = 1.0 - (p / 100.0);
            res = max(res, c + S * res);
        }
        cout << fixed << setprecision(10) << res << endl;
    }
}
