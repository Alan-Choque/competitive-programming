/**
 * Author: Alan Choque / lounger
 * Task: K. Kalculating Damage
 * Date: 7/8/2026 2:24:30 PM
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
    char a, b;
    cin >> a >> b;
    ll p, h;
    cin >> p >> h;
    ll dano = 1;
    if((a == 'F' && b == 'G') || (a == 'G' && b == 'W') || (a == 'W' && b == 'F')){
        dano = p * 2;
    }else{
        dano = p / 2;
    }
    h = max((ll)0, h - dano);
    if(h == 0) cout << "Nocaute!\n";
    else cout << "Sobraram " << h << " pontos de vida!" << endl;
}
