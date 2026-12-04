/**
 * Author: Alan Choque / zoryn
 * Task: B
 * Date: 2:10:11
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
#define SIZE(v) (int)v.size();

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n,x,m;
    cin >> n >>x >> m;
    vl cnt(n + 1, 0);
    fore(i, m){
        int r;
        cin >> r;
        cnt[r]++;
    }
    if(x == 1){
        cout << 0 << endl;
        return 0;
    }
    ll der = 0, izq = 0;
    for(int i = 1; i < x; i++) der += cnt[i];
    for(int i = x; i <= n; i++) izq += cnt[i];
    cout << min(der, izq) << endl;
}
