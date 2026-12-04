/**
 * Author: Alan Choque / lounger
 * Task: $(PROBLEM)
 * Date: $(DATE)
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
#define out(v) for(auto &i : v) cout << i << endl;
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  
#define SIZE(v) (int)v.size()

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n, k, p;
    cin >> n >> k >> p;
    vl res;
    for(ll i = 1; i * i <= n; i++){
        if(n % i == 0){

            ll d1 = i;
            ll d2 = n / i;

            if(d1 <= k && n / d1 <= p){
                res.pb(d1);
            }

            if(d2 != d1 && d2 <= k && n / d2 <= p){
                res.pb(d2);
            }
        }
    }

    sort(all(res));
    cout << SIZE(res) << endl;
    out(res);
}
