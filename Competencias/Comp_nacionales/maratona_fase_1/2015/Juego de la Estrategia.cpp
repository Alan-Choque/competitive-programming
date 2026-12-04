/**
 * Author: Alan Choque / lounger
 * Task: Juego de la Estrategia
 * Date: 7/21/2026 11:07:16 AM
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
    int j, r;
    cin >> j >> r;
    map<int, int> cnt;
    vi a(j + 1, 0);
    int res = 0, valor = 0;
    for(int i = 1; i <= r * j; i++){
        int x;
        cin >> x;
        int pos = ((i - 1) % j) + 1;
        a[pos] += x;
    }
    valor = a[1];
    res = 1;
    for(int i = 1; i <= j; i++){
        if(a[i] >= valor){
            valor = a[i];
            res = i;
        }
    }
    cout << res << endl;

}
