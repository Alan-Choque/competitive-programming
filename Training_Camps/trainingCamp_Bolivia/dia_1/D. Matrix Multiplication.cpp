/**
 * Author: Alan Choque / lounger
 * Task: D. Matrix Multiplication
 * Date: 7/6/2026 2:12:29 PM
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
    freopen("matrix.in","r",stdin);
    freopen("matrix.out","w", stdout);
    int n, m;
    cin >> n >> m;
    vi a(n + 1, 0);
    fore(i, m){
        int u, v;
        cin >> u >> v;
        a[u]++;
        a[v]++;
    }
    ll res = 0;
    for(int i = 1; i <= n; i++){
        res += (ll)a[i] * a[i];
    }
    cout << res << endl;
}
