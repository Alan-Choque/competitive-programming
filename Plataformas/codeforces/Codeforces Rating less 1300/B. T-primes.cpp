/**
 * Author: Alan Choque / lounger
 * Task: B. T-primes
 * Date: 6/3/2026 5:55:01 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <cmath>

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

const int MAXN = 1000005;
vi prime;
vector<bool> es_compuesto(MAXN);

void sieve(ll n){
    fill(es_compuesto.begin(), es_compuesto.begin() + n, false);
    for(int i = 2; i < n; i++){
        if(!es_compuesto[i]) prime.pb(i);
        for(int j = 0; j < SIZE(prime) && i * prime[j] < n; j++){
            es_compuesto[i * prime[j]] = true;
            if(i % prime[j] == 0) break;
        }
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    sieve(1e6);
    while(t--){
        ll x;
        cin >> x;
        ll y = (ll)sqrt(x);
        if(y * y == x && y >= 2 && !es_compuesto[y]) cout << "YES\n";
        else cout << "NO\n";
    }
}
