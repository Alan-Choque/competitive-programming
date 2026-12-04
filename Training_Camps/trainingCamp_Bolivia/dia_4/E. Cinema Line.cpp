/**
 * Author: Alan Choque / lounger
 * Task: E. Cinema Line
 * Date: 7/9/2026 2:44:50 PM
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
    int n;
    cin >> n;
    int c25 = 0, c50 = 0;
    fore(i, n){
        int x;
        cin >> x;
        if(x == 25){
            c25++;
        }else if(x == 50){
            if(c25 >= 1){
                c25--;
            }else{
                cout << "NO\n";
                return 0;
            }
            c50++;
        }else{
            if(c50 >= 1){
                if(c25 >= 1){
                    c50--;
                    c25--;
                }else{
                    cout << "NO\n";
                    return 0;
                }
            }else if(c25 >= 3){
                c25 -= 3;
            }else{
                cout << "NO\n";
                return 0;
            }
        }
    }
    cout << "YES\n";
    return 0;
}
