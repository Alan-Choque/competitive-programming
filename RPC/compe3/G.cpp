/**
 * Author: Alan Choque / zoryn
 * Task: G
 * Date: 11/04/2026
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
typedef __int128_t int128;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll p, q;
    cin >> p >> q;
    for(ll r = 1; r <= 1000000; r++){
        int128 r128 = r;
        int128 p128 = p;
        int128 q128 = q;
        int128 b = p128 * (2 * r128 - 1) - 2 * r128 * q128;
        int128 c = p128 * (r128 * r128 - r128);
        int128 D = b * b - 4 * p128 * c;
        if(D >= 0){
            ll k = sqrtl((long double)D);
            while((int128)(k + 1) * (k + 1) <= D) k++;
            while((int128)k * k > D) k--;
            if((int128)k * k == D){
                int128 num = -b + k;
                int128 den = 2 * p128;
                if(num > 0 && num % den == 0){
                    ll g = (ll)(num / den);
                    if(g >= r){
                        cout << r << " " << g << endl;
                        return 0;
                    }
                }
            }
        }
    }
    cout << "impossible" << endl;
    return 0;
}
