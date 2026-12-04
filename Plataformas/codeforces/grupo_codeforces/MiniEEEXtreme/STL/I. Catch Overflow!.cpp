/**
 * Author: Alan Choque / lounger
 * Task: I. Catch Overflow!
 * Date: 7/23/2026 4:41:06 PM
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
    int n;
    cin >> n;
    stack<ll> numeros;
    ll res = 0;
    ll multiplicador = 1;
    int be = 0;
    fore(i, n){
        string s;
        cin >> s;
        ll x = 1;
        if(s[0] == 'f'){
            cin >> x;
            if(be > 0){
                be++;
                numeros.push(1);
            }else{
                if((double)multiplicador * x > 4294967295LL){
                    be = 1;
                    multiplicador = 4294967295LL + 1;
                }else{
                    multiplicador *= x;
                    numeros.push(x);
                }
            }
        }else if(s[0] == 'e'){
            ll topx = numeros.top();
            numeros.pop();
            if(be > 0){
                be--;
                if(be == 0){
                    multiplicador /= topx;
                }
            }else{
                multiplicador /= topx;
            }
        }else if(s[0] == 'a'){
            if(be > 0 || res + multiplicador > 4294967295LL){
                cout << "OVERFLOW!!!\n";
                return 0;
            }
            res += multiplicador;
        }
    }
    cout << res << endl;
    return 0;
}
