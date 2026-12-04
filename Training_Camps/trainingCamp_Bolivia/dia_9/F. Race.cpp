/**
 * Author: Alan Choque / lounger
 * Task: F. Race
 * Date: 7/16/2026 6:04:50 PM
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
using ull = unsigned long long;
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    vl s(n), v(n);
    fore(i, n){
        cin >> s[i] >> v[i];
    }
    int res = min(n, 2);
    vector<ull> tiempos;
    tiempos.resize(n);
    fore(i, n){
        for(int j = i + 1; j < n; j++){
            tiempos.clear();
            int siempre = 0;
            fore(k, n){
                if(k == i || k == j){
                    continue;
                }
                ll A = (s[j] - s[i]) * (k - i) - (s[k] - s[i]) * (j - i);
                ll B = (v[j] - v[i]) * (k - i) - (v[k] - v[i]) * (j - i);
                if(B == 0){
                    if(A == 0){
                        siempre++;
                    }
                    continue;
                }
                ll num = -A;
                ll dem = B;
                if (dem < 0) {
                    dem = -dem;
                    num = -num;
                }
                if(num < 0){
                    continue;
                }
                ll g = gcd(num, dem);
                num /= g;
                dem /= g;
                ull ke = (ull(num) << 32) | ull(dem);
                tiempos.pb(ke);
            }
            sort(all(tiempos));
            int mejor = 0;
            int actual = 0;
            fore(k, SIZE(tiempos)){
                if(k == 0 || tiempos[k] != tiempos[k - 1]){
                    actual = 1;
                }else {
                    actual++;
                }
                mejor = max(mejor, actual);
            }
            res = max(res, 2 + siempre + mejor);
        }
    }
    cout << res << '\n';
}
