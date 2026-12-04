/**
 * Author: Alan Choque / lounger
 * Task: A. Cinema Line
 * Date: 4/9/2026 11:40:03 AM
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
    vi v(n);
    in(v);
    int a = 0, b = 0, c = 0;
    bool ok = true;
    fore(i, n){
        if(v[i] == 25){
            a++;
        }else if(v[i] == 50){
            if(a <= 0){
                ok = false;
                break;
            }
            a--;
            b++;
        }else{
            if(a <= 0){
                ok = false;
                break;
            }
            if(b <= 0){
                if(a < 3){
                    ok = false;
                    break;
                }
                a -= 3;
                c++;
            }else{
                b--;
                a--;
                c++;
            }
        }
    }
    cout << (ok ? "YES\n" : "NO\n");
}
