/**
 * Author: Alan Choque / zoryn
 * Task: B. One Night At Freddy's
 * Date: 3/8/2026 11:03:45 AM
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
    while(t--){
        int n, m, l;
        cin >> n >> m >> l;
        vi a(n);
        in(a);
        vi d(m , 0);
        int lin = 0;
        for(int i = 1; i <= l; i++){
            sort(rall(d));
            int rest = n - lin;
            int k = min(m, rest + 1);
            d[k - 1]++;
            if(lin < n && a[lin] == i){
                sort(rall(d));
                d[0] = 0;
                lin++;
            }
        }
        int res = 0;
        for(int x : d) res = max(res, x);
        cout << res << endl;
    }
}
