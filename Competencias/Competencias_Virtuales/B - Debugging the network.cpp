/**
 * Author: Alan Choque / lounger
 * Task: B - Debugging the network
 * Date: 10/16/2026 6:07:43 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <cctype>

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
        string s, res = "";
        int k;
        cin >> s >> k;
        ll ola = 0;
        bool ok = 1;
        for(char c: s){
            if(isdigit(c)){
                ola = min(ola*10 + c - '0', (ll)1 * k + 1);
            }else{
                int cnt = max((ll)1, ola);
                if(SIZE(res) + cnt > k){
                    ok = false;
                    break;
                }
                res += string(cnt, c);
                ola = 0;
            }
        }
        if(ok){
            cout << res << endl;
        }else{
            cout << "unfeasible" << endl;
        }
    }
}
