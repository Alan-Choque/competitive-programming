/**
 * Author: Alan Choque / lounger
 * Task: H. Octopus Game
 * Date: 7/16/2026 3:14:04 PM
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

ll cerca(ll a, ll b){
    ll q = a / b;
    ll r = a % b;
    if(2 * abs(r) > abs(b)){
        if((r > 0) == (b > 0)){
            q++;
        }else{
            q--;
        }
    }
    return q;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll a, b;
    cin >> a >> b;
    vll res;
    while(a != 0 && b != 0){
        if(abs(a) >= abs(b)){
            ll k = -cerca(a, b);
            res.pb({1, k});
            a += k * b;
        }else{
            ll k = -cerca(b, a);
            res.pb({2, k});
            b += a * k;
        }
    }
    cout << SIZE(res) << endl;
    for(auto [op, k] : res){
        cout << op << " " << k << endl;
    }
}
