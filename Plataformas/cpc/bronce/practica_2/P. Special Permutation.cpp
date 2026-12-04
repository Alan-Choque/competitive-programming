/**
 * Author: Alan Choque / lounger
 * Task: P. Special Permutation
 * Date: 9/3/2026 8:45:14 PM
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

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        if(n <= 3) {
            cout << -1 << endl;
        }else if(n == 4){
            cout << "3 1 4 2 \n";
        }else{
            int pr = n / 2;
            for(int i = 1; i <= n; i++){
                if(i <= pr){
                    cout << (pr * 2) - (i - 1) * 2 << " ";
                }else if(i == pr + 1){
                    cout << 5 << " ";
                }else{
                    int imp = 1 + (i - pr - 2) * 2;
                    if(imp >= 5) imp += 2;
                    cout << imp << " ";
                }
            }
            cout << endl;
        }
    }
}
