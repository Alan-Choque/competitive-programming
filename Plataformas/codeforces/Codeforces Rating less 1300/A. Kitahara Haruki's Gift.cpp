/**
 * Author: Alan Choque / lounger
 * Task: A. Kitahara Haruki's Gift
 * Date: 3/28/2026 10:09:04 PM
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
    int a1 = 0, a2 = 0;
    if(n == 1){
        cout << "NO\n";
        return 0;
    }
    for(int i = 0; i < n; i++){
        int x;
        cin >> x;
        if(x == 100) a1++;
        else a2++;
    }
    int suma = a1 * 100 + a2 * 200;
    if(suma % 200 != 0){
        cout << "NO\n";
    }else{
        int mitad = suma / 2;
        bool res = false;
        for(int i = 0; i <= a2; i++){
            if(200 * i <= mitad && mitad - 200 * i <= a1 * 100) res = true;
        }
        if(res) cout << "YES\n";
        else cout << "NO\n";
    }
    return 0;
}
