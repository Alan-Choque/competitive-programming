/**
 * Author: Alan Choque / lounger
 * Task: B. Oolimry and Suffix Array
 * Date: 7/27/2026 3:56:37 PM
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

const ll MOD = 998244353;

ll binpow(ll a, ll b){
    ll res = 1;
    while(b){
        if(b & 1) res = res * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return res;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, k;
    cin >> n >> k;
    vi sa(n), pos(n + 1);
    fore(i, n){
        cin >> sa[i];
        pos[sa[i]] = i;
    }
    pos[n] = -1;
    int cambios = 0;
    fore(i, n - 1){
        int x = sa[i];
        int y = sa[i + 1];
        if(pos[x + 1] > pos[y + 1]) cambios++;
    }
    if(cambios >= k){
        cout << 0 << endl;
        return 0;
    }
    int N = n + k - cambios - 1;
    vl fact(N + 1), ifact(N + 1);
    fact[0] = 1;
    for(int i = 1; i <= N; i++){
        fact[i] = fact[i - 1] * i % MOD;
    }
    ifact[N] = binpow(fact[N], MOD - 2);
    for(int i = N; i >= 1; i--){
        ifact[i - 1] = ifact[i] * i % MOD;
    }
    ll res = fact[N];
    res = res * ifact[n] % MOD;
    res = res * ifact[N - n] % MOD;
    cout << res << endl;
}
