/**
 * Author: Alan Choque / lounger
 * Task: G. Equal Stacks
 * Date: 7/22/2026 10:14:00 PM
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
    int a, b, c;
    cin >> a >> b >> c;
    deque<ll> x;
    deque<ll> y;
    deque<ll> z;
    ll suma1 = 0, suma2 = 0, suma3 = 0;
    fore(i, a){
        int valor;
        cin >> valor;
        x.push_back(valor);
        suma1 += valor;
    }
    fore(i, b){
        int valor;
        cin >> valor;
        y.push_back(valor);
        suma2 += valor;
    }
    fore(i, c){
        int valor;
        cin >> valor;
        z.push_back(valor);
        suma3 += valor;
    }
    bool valido = false;
    while(!(suma1 == suma2 && suma2 == suma3)){
        ll maximo = max({suma1, suma2, suma3});
        if(suma1 == maximo && !x.empty()){
            suma1 -= x.front();
            x.pop_front();
        }
        else if(suma2 == maximo && !y.empty()){
            suma2 -= y.front();
            y.pop_front();
        }
        else if(suma3 == maximo && !z.empty()){
            suma3 -= z.front();
            z.pop_front();
        }
    }
    cout << suma1 << endl;
}
