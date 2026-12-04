/**
 * Author: Alan Choque / lounger
 * Task: C. Cost of a Bracket Sequence
 * Date: 6/9/2026 11:10:48 AM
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
        int s, k;
        cin >> s >> k;
        string p;
        cin >> p;
        vi pl;
        vii pares;
        fore(i, s){
            if(p[i] == '(') pl.pb(i);
            else{
                if(!pl.empty()){
                    int pos = pl.back();
                    pl.pop_back();
                    pares.pb({pos, i});
                }
            }
        }
        vi pref(s + 1, 0), suf(s + 1, 0);
        fore(i, s){
            pref[i + 1] = pref[i];

            if(p[i] == '('){
                pref[i + 1]++;
            }
        }
        foree(i, s){
            suf[i] = suf[i + 1];

            if(p[i] == ')'){
                suf[i]++;
            }
        }
        int corte = 0;
        int best = pref[0] + suf[0];
        for(int i = 1; i <= s; i++){
            int act = pref[i] + suf[i];
            if(act < best){
                best = act;
                corte = i;
            }
        }
        string res(s, '0');
        int can = min(k, SIZE(pares));
        int usados = 0;
        fore(i, corte){
            if(usados < can && p[i] == '('){
                res[i] = '1';
                usados++;
            }
        }
        for(int i = corte; i < s; i++){
            if(usados < can && p[i] == ')'){
                res[i] = '1';
                usados++;
            }
        }
        cout << res << '\n';
    }
}
