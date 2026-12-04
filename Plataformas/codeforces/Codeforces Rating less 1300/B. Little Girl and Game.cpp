/**
 * Author: Alan Choque / lounger
 * Task: B. Little Girl and Game
 * Date: 3/24/2026 8:39:08 PM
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
    string s;
    cin >> s;
    int tam = SIZE(s);
    vi a(26, 0);
    for(int i = 0; i < tam; i++){
        a[s[i] - 'a']++;
    }
    int co = 0;
    for(int i = 0; i < SIZE(a); i++){
        if(a[i] % 2 != 0) co++;
    }
    if(co == 1 || co == 0) cout << "First\n";
    else{
        if((co - 1) % 2 == 0) cout << "First\n";
        else cout << "Second\n";
    }
}
