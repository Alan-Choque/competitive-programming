/**
 * Author: Alan Choque / lounger
 * Task: B. Inscribed Figures
 * Date: 7/24/2026 2:20:50 PM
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
    vi a(n);
    in(a);
    ll res = 0;
    for(int i = 1; i < n; i++){
        int x = a[i-1];
        int y = a[i];
        if((x == 2 && y == 3) || (x == 3 && y == 2)){
            cout << "Infinite\n";
            return 0;
        }
        if((x == 1 && y == 2) || (x == 2 && y == 1)){
            res+=3;
        }else{
            res+=4;
        }
        if(i >= 2 && a[i - 2] == 3 && a[i - 1] == 1 && a[i] == 2){
            res--;
        }
    }
    cout << "Finite\n";
    cout << res << endl;
}
