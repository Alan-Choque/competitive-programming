/**
 * Author: Alan Choque / lounger
 * Task: G. Maximaze XOR sum
 * Date: 7/16/2026 4:16:59 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <cmath>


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

using ull = unsigned long long;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll n;
    cin >> n;
    vl a(n);
    vl b(n);
    in(a);
    in(b);
    ull xa  = 0, xb =0;
    fore(i, n){
        xa ^= a[i];
        xb ^= b[i];
    }
    const int BITS = 61;
    ull fullmask = (1ULL << BITS) - 1;
    ull mask = fullmask ^ (xa ^ xb);
    vector<ull> bas(BITS);
    vector<ull> w(BITS);
    vi index;
    int gen = 0;
    fore(i, n){
        ull x = (a[i] ^ b[i]) & mask;
        ull usado = 0;
        for(int bit = BITS - 1; bit >= 0; bit--){
            if(((x >> bit) & 1ULL) == 0){
                continue;
            }
            if(bas[bit]){
                x ^= bas[bit];
                usado ^= w[bit];
            }else{
                ull id = 1ULL << gen;
                gen++;
                usado ^= id;
                bas[bit] = x;
                w[bit] = usado;
                index.pb(i + 1);
                break;
            }
        }
    }
    ull actual = xa & mask;
    ull sel = 0;
    for(int bit = BITS - 1; bit >= 0; bit--){
        if(bas[bit] && (actual ^ bas[bit]) > actual){
            actual ^= bas[bit];
            sel ^= w[bit];
        }
    }
    vi res;
    fore(i, gen){
        if((sel >> i) & 1ULL){
            res.pb(index[i]);
        }
    }
    ull resu = (xa ^ xb) + 2ULL * actual;
    cout << resu << " " << SIZE(res) << endl;
    for(auto i : res){
        cout << i << " ";
    }
    cout << endl;
}

