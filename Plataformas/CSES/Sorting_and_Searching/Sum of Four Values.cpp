/**
 * Author: Alan Choque / lounger
 * Task: Sum of Four Values
 * Date: 6/26/2026 11:55:04 AM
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
    int n, x;
    cin >> n >> x;
    vl a(n);
    in(a);
    map<ll, pii>  suma;
    fore(j, n){
        for(int k = j + 1; k < n; k++){
            ll need = x - a[j] - a[k];
            if(suma.count(need)){
                cout << suma[need].ff + 1 << ' ' << suma[need].ss + 1 << ' ' << j + 1  << ' ' << k + 1 << '\n';
                return 0;
            }
        }
        for(int i = 0; i < j; i++){
            suma[a[i] + a[j]] = {i, j};
        }
    }
    cout << "IMPOSSIBLE\n";
    return 0;
}
