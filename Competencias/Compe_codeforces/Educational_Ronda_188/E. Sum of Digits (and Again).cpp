/**
 * Author: Alan Choque / zoryn
 * Task: E. Sum of Digits (and Again)
 * Date: 3/16/2026 12:01:55 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <string>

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

int sumar_digitos(int n){
    int res = 0;
    while(n > 0){
        res += n % 10;
        n /= 10;
    }
    return res;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        string s;
        cin >> s;
        int D = 0;
        vi cont(10, 0);
        for(char c : s){
            D += c - '0';
            cont[c - '0']++;
        }
        if(s.size() == 1){
            cout << s << endl;
            continue;
        }
        for(int i = 1; i <= D; i++){
            int actual = i;
            int suma  = 0;
            vi digitos(10, 0);
            vector<string> fila;
            while(actual > 9){
                suma += actual;
                fila.pb(to_string(actual));
                int temp = actual;
                while(temp > 0){
                    digitos[temp % 10]++;
                    temp /= 10;
                }
                actual = sumar_digitos(actual);
            }
            suma += actual * 2;
            fila.pb(to_string(actual));
            digitos[actual]++;
            if(suma == D){
                bool flag = true;
                for(int k = 0; k < 10; k++){
                    if(digitos[k] > cont[k]){
                        flag = false;
                        break;
                    }
                }
                if(flag){
                    fore(i, 10){
                        cont[i] -= digitos[i];
                    }
                    string res = "";
                    for(int j = 1; j <= 9; j++){
                        if(cont[j] > 0){
                            res += to_string(j);
                            cont[j]--;
                            break;
                        }
                    }
                    for(int j = 0; j <= 9; j++){
                        while(cont[j] > 0){
                            res += to_string(j);
                            cont[j]--;
                        }
                    }
                    for(string str : fila){
                        res += str;
                    }
                    cout << res << endl;
                    break;
                }
            }
        }
    }
    return 0;
}
