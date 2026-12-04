/**
 * Author: Alan Choque / lounger
 * Task: A. Supercentral Point
 * Date: 3/8/2026 9:08:18 PM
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
#define in for(auto &i : v) cin >> i;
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
    vii puntos(t);
    fore(i, t){
        int a, b;
        cin >> a >> b;
        puntos[i] = mp(a, b);
    }
    int res = 0;
    fore(i, t){
        int s = 0;
        fore(j, t){
            if(puntos[i].ff == puntos[j].ff && puntos[i].ss < puntos[j].ss) s |= 1;
            if(puntos[i].ff == puntos[j].ff && puntos[i].ss > puntos[j].ss) s |= 2;
            if(puntos[i].ss == puntos[j].ss && puntos[i].ff < puntos[j].ff) s |= 4;
            if(puntos[i].ss == puntos[j].ss && puntos[i].ff > puntos[j].ff) s |= 8;
        }
        if(s == 15) res++;
    }
    cout << res << endl;
}
