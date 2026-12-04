/**
 * Author: Alan Choque / lounger
 * Task: C. UCL Game Night
 * Date: 7/14/2026 4:00:41 PM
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
        int n, m, k;
        cin >> n >> m >> k;
        vvi g(n, vi(m));
        fore(i, n){
            fore(j, m){
                cin >> g[i][j];
            }
        }
        ll res = 0;
        fore(top, n){
            vi col(m, 0);
            for(int bot = top; bot < n; bot++){
                for(int i = 0; i < m; i++){
                    col[i] += g[bot][i];
                }
                int l = 0;
                int suma = 0;
                for(int r = 0; r < m; r++){
                    suma += col[r];
                    while(l <= r && suma > k){
                        suma -= col[l];
                        l++;
                    }
                    ll h  = bot - top + 1;
                    ll w = r - l + 1;
                    res = max(res, h * w);
                }
            }
        }
        cout << res << endl;
    }
}
