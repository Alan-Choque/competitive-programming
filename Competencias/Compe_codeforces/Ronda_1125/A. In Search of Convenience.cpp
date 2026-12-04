/**
 * Author: Alan Choque / lounger
 * Task: A. In Search of Convenience
 * Date: 10/7/2026 10:47:43 AM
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
    int t;
    cin >> t;
    while(t--){
        int x, y, r;
        cin >> x >> y >> r;
        bool ok = false;
        for(int i = -r; i <= r; i++){
            for(int j = -r; j <= r; j++){
                if(i * i + j * j == r * r){
                    cout << x + i << " " << j + y << endl;
                    ok = true;
                    break;
                }
            }
            if(ok) break;
        }
        if(!ok){
            cout << -1 << endl;
        }
    }
}
