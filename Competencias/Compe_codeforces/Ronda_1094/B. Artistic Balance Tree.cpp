/**
 * Author: Alan Choque / zoryn
 * Task: B. Artistic Balance Tree
 * Date: 4/25/2026 10:47:04 AM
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

ll mejor(vl &v, int lim){
    if(lim == 0) return 0;
    sort(rall(v));

    ll act = 0;
    ll best = LLONG_MIN;
    int toma = min(lim, SIZE(v));

    fore(i, toma){
        act += v[i];
        best = max(best, act);
    }

    return best;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n, m;
        cin >> n >> m;
        vl a(n);
        in(a);
        vl imp, par;
        ll total = 0;
        fore(i, n){
            total += a[i];
            if((i + 1) & 1) imp.pb(a[i]);
            else par.pb(a[i]);
        }
        int ci = 0, cp = 0;
        fore(i, m){
            int xi;
            cin >> xi;
            if(xi & 1) ci++;
            else cp++;
        }
        ll marcado = 0;
        marcado += mejor(imp, ci);
        marcado += mejor(par, cp);
        cout << total - marcado << '\n';        
    }
}
