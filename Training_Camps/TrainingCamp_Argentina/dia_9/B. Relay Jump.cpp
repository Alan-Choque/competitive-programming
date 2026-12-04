/**
 * Author: Alan Choque / lounger
 * Task: B. Relay Jump
 * Date: 7/30/2026 4:04:23 PM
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
    int n, s;
    cin >> n >> s;
    s--;
    vll p(n), q(n);
    ll px = 0, py = 0;
    ll qx = 0, qy = 0;
    fore(i, n){
        cin >> p[i].ff >> p[i].ss;
        cin >> q[i].ff >> q[i].ss;
        px += p[i].ff;
        py += p[i].ss;
        qx += q[i].ff;
        qy += q[i].ss;
    }
    ll tx = qx - px + 2 * p[s].ff;
    ll ty = qy - py + 2 * p[s].ss;
    fore(i, n){
        if(2 * q[i].ff == tx && 2 * q[i].ss == ty){
            cout << i + 1 << endl;
            return 0;
        }
    }
}
