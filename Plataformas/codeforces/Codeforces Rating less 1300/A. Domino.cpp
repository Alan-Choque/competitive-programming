/**
 * Author: Alan Choque / lounger
 * Task: A. Domino
 * Date: 4/7/2026 8:00:12 PM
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
    int t, sumaA = 0, sumaB = 0, c = 0;
    cin >> t;
    while(t--){
        int a, b;
        cin >> a >> b;
        sumaA += a;
        sumaB += b;
        if((a - b) % 2 != 0) c++;
    }
    if((sumaA + sumaB) % 2 != 0){
        cout << -1 << endl;
    }else if(c > 0){
        cout << (sumaA % 2 != 0) << endl;
    }else if(sumaA % 2 == 0){
        cout << 0 << endl;
    }else{
        cout << -1 << endl;
    }
}
