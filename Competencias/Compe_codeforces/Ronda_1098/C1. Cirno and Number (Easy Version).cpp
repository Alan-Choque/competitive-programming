/**
 * Author: Alan Choque / lounger
 * Task: C1. Cirno and Number (Easy Version)
 * Date: 5/16/2026 10:59:44 AM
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
        ll a;
        int n;
        cin >> a >> n;
        vi d(n);
        in(d);
        string s = to_string(a);
        int m = SIZE(s);
        vector<ll> cand;
        auto add = [&](string x){
            if(SIZE(x) > 1 && x[0] == '0') return;
            cand.push_back(stoll(x));
        };
        if(m > 1){
            string x(m - 1, char('0' + d[1]));
            add(x);
        }
        {
            string x = "";
            int primero = d[0];
            if(primero == 0) primero = d[1];
            x += char('0' + primero);
            for(int i = 1; i <= m; i++) x += char('0' + d[0]);
            add(x);
        }
        string pref = "";
        fore(i, m){
            int act = s[i] - '0';
            for(int x : d){
                if(i == 0 && m > 1 && x == 0) continue;
                if(x == act) continue;
                string aux = pref + char('0' + x);
                if(x < act){
                    while(SIZE(aux) < m) aux += char('0' + d[1]);
                }else{
                    while(SIZE(aux) < m) aux += char('0' + d[0]);
                }
                add(aux);
            }
            bool ok = false;
            for(int x : d){
                if(x == act) ok = true;
            }
            if(!ok) break;
            pref += s[i];
            if(i == m - 1) add(pref);
        }
        ll res = LLONG_MAX;
        for(ll x : cand){
            res = min(res, llabs(a - x));
        }
        cout << res << "\n";
    }

}
