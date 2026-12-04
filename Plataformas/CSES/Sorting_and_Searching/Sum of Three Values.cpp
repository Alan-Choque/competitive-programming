/**
 * Author: Alan Choque / lounger
 * Task: Sum of Three Values
 * Date: 6/26/2026 10:11:00 AM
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
    int n, x;
    cin >> n >> x;
    vll a(n);
    fore(i, n){
        int d;
        cin >> d;
        a[i] = {d, i};
    }
    sort(all(a));
    fore(i, n - 1){
        ll l = i + 1;
        ll r = n - 1;
        ll suma = 0;
        while(l < r){
            suma = a[l].ff + a[r].ff + a[i].ff;
            if(suma == x){
                cout << ++a[i].ss << ' ' << ++a[l].ss << ' ' << ++a[r].ss << '\n';
                return 0;
            }else if(suma < x){
                l++;
            }else{
                r--;
            }
        }
    }
    cout << "IMPOSSIBLE\n";
    return 0;
}
