/**
 * Author: Alan Choque / lounger
 * Task: C. 0mar and Alternating Sums
 * Date: 7/12/2026 11:41:48 AM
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

const ll MOD = 1e9 + 7;
const int MAXN = 200005;

vl pot2(MAXN);

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    pot2[0] = 1;
    for(int i = 1; i < MAXN; i++){
        pot2[i] = pot2[i - 1] * 2 % MOD;
    }
    while(t--){
        int n;
        cin >> n;
        vl a(n);
        in(a);
        int cm1 = 0;
        while(cm1 < n && a[cm1] == -1){
            cm1++;
        }
        int posi = n - cm1;
        int difi = 0;
        int conse = 0;
        ll prev = -1;
        for(int i = cm1; i < n;){
            ll v = a[i];
            if(prev != -1 && v == prev + 1){
                conse++;
            }
            difi++;
            prev = v;
            int j = i;
            while(j < n && a[j] == v){
                j++;
            }
            i = j;
        }
        ll posi0 = pot2[posi - difi];
        ll c1 = posi0 * conse % MOD;
        ll em;
        ll om;
        if(cm1 == 0){
            em = 1;
            om = 0;
        }else{
            em = pot2[cm1 - 1];
            om = pot2[cm1 - 1];
        }
        ll res = em * posi0 % MOD;
        res += om * c1 % MOD;
        res %= MOD;
        cout << res << endl;
    }
}
