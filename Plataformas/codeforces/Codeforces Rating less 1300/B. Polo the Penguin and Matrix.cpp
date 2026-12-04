/**
 * Author: Alan Choque / lounger
 * Task: B. Polo the Penguin and Matrix
 * Date: 6/4/2026 8:08:19 PM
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
    int n, m, d;
    cin >> n >> m >> d;
    vi a(n * m);
    fore(i, n * m){
        cin >> a[i];
    }
    int base = a[0] % d;
    for(int i = 1; i < n * m; i++){
        if(a[i] % d != base){
            cout << -1 << '\n';
            return 0;
        }
    }
    sort(all(a));
    int target = a[(n * m) / 2], res = 0;
    fore(i, n * m){
        res += abs(a[i] - target) / d;
    }
    cout << res << '\n';
}
