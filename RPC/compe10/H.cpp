/**
 * Author: Alan Choque / lounger
 * Task: $(PROBLEM)
 * Date: $(DATE)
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

double PI = acos(-1.0);

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        double r, R, h;
        cin >> r >> R >> h;
        double lo = 0, hi = h;
        double total = PI * h *(R*R + r*r + R*r) / 3.0;
        fore(i, 100){
            double mid = (lo + hi) / 2.0;
            double rm = r + (R - r) * mid / h;
            double vmid = PI * mid * (r * r + rm * rm + r*rm) / 3.0;
            if(vmid < total / 2.0) lo = mid;
            else hi = mid;
        }
        cout << fixed << setprecision(10) << (lo + hi) / 2.0 << '\n';
    }
}
