/**
 * Author: Alan Choque / lounger
 * Task: $(PROBLEM)
 * Date: $(DATE)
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
    ll n = SIZE(s);
    ll total = n * (n + 1) / 2;
    ll suma = 0;
    for(int d = 1; d <= 9; d++){
        ll malos = 0, len = 0;
        for(char ch : s){
            if(ch - '0' < d) len++;
            else{
                malos += len * (len + 1) / 2;
                len = 0;
            }
        }
        malos += len * (len + 1) / 2;
        suma += total - malos;
    }
    if(suma == 0){
        cout << 0 << endl;
        return 0;
    }
    ll g = gcd(suma, total);
    suma /= g;
    total /= g;
    ll entero = suma / total;
    ll resto = suma % total;
    if(resto == 0) cout << entero << endl;
    else if(entero == 0) cout << resto << '/' << total << endl;
    else cout << entero << " " << resto << '/' << total << endl;
    return 0;
}

