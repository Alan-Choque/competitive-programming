/**
 * Author: Alan Choque / lounger
 * Task: B. KiaKio and Squared Numbers
 * Date: 9/26/2026 11:02:05 AM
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

int faro(int x){
    int suma = 0;
    while(x){
        int d = x % 10;
        suma += d * d;
        x /=10;
    }
    return suma;
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        vi a(n);
        in(a);
        map<int, int> cnt;
        for(int x: a){
            fore(i, 30){
                x = faro(x);
            }
            cnt[x]++;
        }
        int res = 0;
        for(auto [x, c] : cnt){
            res += 1LL * c * (c - 1) / 2;
        }
        cout << res << endl;

    }
}
