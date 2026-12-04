/**
 * Author: Alan Choque / lounger
 * Task: U. Minimizing Difference
 * Date: 7/9/2026 6:56:09 PM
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
    int n, k;
    cin >> n >> k;
    vl a(n);
    in(a);
    sort(all(a));
    ll l = 0;
    ll r = n - 1;
    while(l < r && k > 0){
        ll cantIzq = l + 1;
        ll cantDer = n - r;
        if(cantIzq <= cantDer){
            ll difi = a[l + 1] - a[l];
            ll costo = difi * cantIzq;
            if(costo <= k){
                k -= costo;
                l++;
            }else{
                a[l] += k / cantIzq;
                k = 0;
            }
        }else{
            ll difi = a[r] - a[r - 1];
            ll costo = difi * cantDer;
            if(costo <= k){
                k -= costo;
                r--;
            }
            else{
                a[r] -= k / cantDer;
                k = 0;
            }
        }
    }
    cout << a[r] - a[l] << endl;
}
