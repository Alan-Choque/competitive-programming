/**
 * Author: Alan Choque / lounger
 * Task: L. Absolute Minima
 * Date: 7/29/2026 9:13:54 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <queue>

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
    priority_queue<ll> l;
    priority_queue<ll, vl, greater<ll>> r;
    ll sumab = 0, sumal = 0, sumar = 0;
    while(t--){
        int tipo;
        cin >> tipo;
        if(tipo == 1){
            ll a, b;
            cin >> a >> b;
            sumab += b;
            l.push(a);
            sumal += a;
            ll x = l.top();
            l.pop();
            sumal -= x;
            sumar += x;
            r.push(x);
            if (SIZE(l) < SIZE(r)) {
                ll x = r.top();
                r.pop();
                sumar -= x;
                sumal += x;
                l.push(x);
            }

        }else{
            ll x = l.top();
            ll res = x * (ll)SIZE(l) - sumal - x * (ll)SIZE(r) + sumar + sumab;
            cout << x << " " << res << endl;
        }
    }
}
