/**
 * Author: Alan Choque / zoryn
 * Task: B. Cyclists
 * Date: 3/14/2026 11:01:45 AM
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
#define SIZE(v) (int)(v.size())

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n, k, p;
        ll m;
        cin >> n >> k >> p >> m;
        vi a(n);
        in(a);
        int target = a[p - 1];
        ll costoIn = target;
        ll costoCi = target;
        if( k == 1){
            fore(i, p - 1) costoIn += a[i];
            fore(i, n){
                if(i != p - 1) costoCi += a[i];
            }
        }else{
            vi antes;
            fore(i, p - 1) antes.pb(a[i]);
            sort(all(antes));
            if(p > k){
                fore(i, p - k) costoIn += antes[i];
            }
            vi otros;
            fore(i, n){
                if(i != p  - 1) otros.pb(a[i]);

            }
            sort(all(otros));
            if(n > k){
                fore(i, n - k) costoCi += otros[i];
            }
        }
        if(m < costoIn){
            cout << 0 << endl;
        }else{
            m -= costoIn;
            cout << 1 + (m / costoCi) << endl;
        }
    }
}
