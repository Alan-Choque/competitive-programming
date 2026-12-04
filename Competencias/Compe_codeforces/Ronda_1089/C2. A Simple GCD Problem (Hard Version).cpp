/**
 * Author: Alan Choque / zoryn
 * Task: C2. A Simple GCD Problem (Hard Version)
 * Date: 3/29/2026 11:12:57 AM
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
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        vl a(n), b(n);
        in(a);
        in(b);
        if (n == 1) {
            if (b[0] >= 1 && !(b[0] == 1 && a[0] == 1)) cout << 1 << "\n";
            else cout << 0 << "\n";
            continue;
        }
        map<ll, int> dp;
        for (int i = 0; i < n; i++){
            ll gcdizq = (i == 0) ? 0 : gcd(a[i-1], a[i]);
            ll gcdder = (i == n-1) ? 0 : gcd(a[i], a[i+1]);
            ll Li;
            if (i == 0) Li = gcdder;
            else if (i == n-1) Li = gcdizq;
            else Li = lcm(gcdizq, gcdder);
            //ll izq = (i == 0) ? 1 : a[i - 1] / gcdizq;
            //ll der = (i == n - 1) ? 1 : a[i + 1] / gcdder;
            map<ll, int> validos;
            validos[a[i]] = 0;
            if(Li <= b[i] && Li != a[i]){
                if(validos.find(Li) == validos.end() || validos[Li] < 1) validos[Li] = 1;
            }
            ll limite = b[i] / Li;
            int primos = 0;
            for(ll p = 2; p <= limite; p++){
                bool esprimo = true;
                for(ll d = 2; d * d <= p; d++){
                    if(p % d == 0){ 
                        esprimo = false; 
                        break; 
                    }
                }
                if(esprimo){
                    ll nuevo_val = Li * p;
                    if(nuevo_val != a[i]){
                        if(validos.find(nuevo_val) == validos.end() || validos[nuevo_val] < 1){
                            validos[nuevo_val] = 1;
                        }
                    }
                    primos++;
                    if(primos == 30) break;
                }
            }
            map<ll, int> sigdp;
            if(i == 0){
                sigdp = validos;
            }else{
                for(auto& [val_actual, costo_actual] : validos){
                    int mejor = -1;
                    for (auto& [val_prev, costo_prev] : dp) {
                        if (gcd(val_prev, val_actual) == gcdizq) {
                            mejor = max(mejor, costo_prev + costo_actual);
                        }
                    }
                    if(mejor != -1){
                        sigdp[val_actual] = mejor;
                    }
                }
            }
            dp = sigdp;
        }
        int res = 0;
        for(auto& [val, costo] : dp){
            res = max(res, costo);
        }
        cout << res << "\n";
    }
    return 0;
}
