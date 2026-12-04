/**
 * Author: Alan Choque / lounger
 * Task: F1. Elections in Saransk (easy version)
 * Date: 6/12/2026 10:52:47 AM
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

const ll MOD = 1000000007;
const int MAX = 500000;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    vi cnt(MAX + 1, 0);
    while(t--){
        int n, x;
        cin >> n >> x;
        vi a(n);
        in(a);
        vi usados;
        fore(i, n){
            int num = a[i];
            for(ll d = 2; d * d <= num; d++){
                if(num % d == 0){
                    int c = 0;
                    while(num % d == 0){
                        num /= d;
                        c++;
                    }
                    if(cnt[d] == 0){
                        usados.pb(d);
                    }
                    cnt[d] += c;
                }
            }
            if(num > 1){
                if(cnt[num] == 0){
                    usados.pb(num);
                }
                cnt[num]++;
            }
        }
        ll res = 1;
        for(int p : usados){
            res = res * (cnt[p] + 1) % MOD;
            cnt[p] = 0;
        }
        cout << res << '\n';
    }
    return 0;
}
