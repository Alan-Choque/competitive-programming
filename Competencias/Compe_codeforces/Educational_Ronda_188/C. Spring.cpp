/**
 * Author: Alan Choque / zoryn
 * Task: C. Spring
 * Date: 3/16/2026 11:05:16 AM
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

ll lcmO(ll x, ll y, ll m) {
    if (x == 0 || y == 0) return m + 1;
    ll g = gcd(x, y);
    if (y > m / (x / g)) return m + 1; 
    return (x / g) * y;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        ll a, b, c, m;
        cin >> a >> b >> c >> m;
        ll nA = m / a;
        ll nB = m / b;
        ll nC = m / c;
        ll nAB = m / lcmO(a, b, m);
        ll nAC = m / lcmO(a, c, m);
        ll nBC = m / lcmO(b, c, m);
        ll nABC = m / lcmO(lcmO(a, b, m), c, m);
        ll resA = 6 * nA - 3 * nAB - 3 * nAC + 2 * nABC;
        ll resB = 6 * nB - 3 * nAB - 3 * nBC + 2 * nABC;
        ll resC = 6 * nC - 3 * nAC - 3 * nBC + 2 * nABC;
        cout << resA << " " << resB << " " << resC << "\n";
    }
    return 0;
}
