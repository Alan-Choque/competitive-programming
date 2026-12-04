/**
 * Author: Alan Choque / lounger
 * Task: E. Counting Sort
 * Date: 11/10/2026 11:31:17 AM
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

const ll MOD = 1e6;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    ll A, B, a;
    cin >> n >> A >> B >> a;
    vi frec(MOD + 1, 0);
    fore(i, n){
        ll sig = ((A * a + B) % MOD) + 1;
        frec[sig]++;
        a = sig;
    }
    for(int i =0; i < MOD + 1; i++){
        if(frec[i] != 0){
            while(frec[i] > 0){
                cout << i << " ";
                frec[i]--;
            }
        }
    }
    cout << endl;
}
