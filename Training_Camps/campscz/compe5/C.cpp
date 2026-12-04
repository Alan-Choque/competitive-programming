/**
 * Author: Alan Choque / lounger
 * Task: C - Circulo del Poligono
 * Date: 5/30/2026
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>

using namespace std;

#define ll long long
#define ld long double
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
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ld v, s;
    cin >> v >> s;
    ld pi = acosl((ll)-1.0);
    ld radio = s / ((ll)2.0 * sinl(pi / v));
    ld area = pi * radio * radio;
    cout << fixed << setprecision(12) << area << endl;

    return 0;
}
