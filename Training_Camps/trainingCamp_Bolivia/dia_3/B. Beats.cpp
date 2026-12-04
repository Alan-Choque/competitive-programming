/**
 * Author: Alan Choque / lounger
 * Task: B. Beats
 * Date: 7/8/2026 2:46:49 PM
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
    int n, q;
    cin >> n >> q;
    vl a(n);
    in(a);
    while(q--){
        int op, l, r;
        cin >> op >> l >> r;
        l--, r--;
        if(op == 1){
            ll x;
            cin >> x;
            for(int i = l; i <= r; i++){
                a[i] %= x;
            }
        }else if(op == 2){
            ll x;
            cin >> x;
            for(int i = l; i <= r; i++){
                a[i] = max(a[i], x);
            }
        }else{
            ll suma = 0;
            for(int i = l; i <= r; i++){
                suma += a[i];
            }
            cout << suma << endl;
        }
    }
}
