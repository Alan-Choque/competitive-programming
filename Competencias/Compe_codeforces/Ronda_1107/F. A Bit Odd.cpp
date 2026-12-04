/**
 * Author: Alan Choque / lounger
 * Task: F. A Bit Odd
 * Date: 6/30/2026 12:34:40 PM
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
        int n;
        cin >> n;
        string s;
        cin >> s;
        bool ganador = false;
        int unos = 0;
        fore(i, n){
            if(s[i] == '0'){
                if(unos % 2 == 1){
                    ganador = true;
                }
            }else{
                unos++;
            }
        }
        int ceros = 0;
        foree(i,n){
            if(s[i] == '1'){
                if(ceros % 2 == 1){
                    ganador = true;
                }
            }else{
                ceros++;
            }
        }
        if(ganador){
            cout << "Alice\n";
        }else{
            cout << "Bob\n";
        }
    }
    return 0;
}
