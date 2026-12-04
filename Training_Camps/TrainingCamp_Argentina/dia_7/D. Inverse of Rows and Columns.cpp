/**
 * Author: Alan Choque / lounger
 * Task: D. Inverse of Rows and Columns
 * Date: 7/28/2026 2:45:31 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <cstdio>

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

const int MAXN = 205;

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    vector<bitset<MAXN>> a(n);
    fore(i, n){
        fore(j, m){
            int x;
            cin >> x;
            a[i][j] = x;
        }
    }
    bitset<MAXN> todos;
    fore(i, m){
        todos[i] = 1;
    }
    vector<bitset<MAXN>> sufijo(m + 1);
    for(int i = m - 1; i >= 0; i--){
        sufijo[i] = sufijo[i + 1];
        sufijo[i][i] = 1;
    }
    for(int poda = 0; poda <= n * m; poda++){
        int filac = poda / m;
        int colac = poda % m;
        vector<bitset<MAXN>> transfor(n);
        fore(i, n){
            if(i < filac){
                transfor[i] = a[i];
            }else if(i > filac || filac == n){
                transfor[i] = a[i] ^ todos;
            }else{
                transfor[i] = a[i] ^ sufijo[colac];
            }
        }
        bitset<MAXN> referencia = transfor[0];
        bitset<MAXN> inversa = referencia ^ todos;
        string filas(n, '0');
        bool ok = 1;
        fore(i, n){
            if(transfor[i] == referencia){
                filas[i] = '0';
            }else if(transfor[i] == inversa){
                filas[i] = '1';
            }else{
                ok = 0;
                break;
            }
        }
        if(!ok) continue;
        string columnas(m, '0');
        fore(j, m){
            columnas[j] = referencia[j] ? '1' : '0';
        }
        cout << "YES\n";
        cout << filas << endl;
        cout << columnas << endl;
        return 0;
    }
    cout << "NO\n";
    return 0;
        

}
