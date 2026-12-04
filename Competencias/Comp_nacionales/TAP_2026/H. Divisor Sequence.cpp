/**
 * Author: Alan Choque / lounger
 * Task: H. Divisor Sequence
 * Date: 9/5/2026 4:05:05 PM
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

vl calc(int n){
    vl suma(n + 1);
    for(int i = 1; i <= n / 2; i++){
        for(int j = 2 * i; j <= n; j+=i){
            suma[j] += i;
        }
    }
    return suma;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    vi a(n);
    int mx = 0;
    fore(i, n){
        cin >> a[i];
        mx = max(mx, a[i]);
    }
    vl temp = calc(mx);
    ll lim = 0;
    fore(i, n){
        lim = max(lim, temp[a[i]]);
    }
    vl suma = calc(lim);
    for(int x :  a){
        int y = suma[x];
        cout << x << " ";
        if(x == y){
           cout << "perfecto\n";
           continue;
        }
        bool rom = y > 0 && suma[y] == x;
        bool abun = y > x;
        if(rom) cout << "romantico ";
        if(abun) cout << "abundante ";
        if(!rom && !abun) cout << "complicado ";
        cout << endl;
    }
}
