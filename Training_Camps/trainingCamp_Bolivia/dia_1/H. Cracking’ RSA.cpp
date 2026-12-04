/**
 * Author: Alan Choque / lounger
 * Task: H. Cracking’ RSA
 * Date: 7/6/2026 5:19:50 PM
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

bool primo(int x){
    if(x < 2) return false;
    for(int i = 2; i * i <= x; i++){
        if(x % i == 0) return false;
    }
    return true;
}

string limpio(string s){
    int i = 0;
    while(i + 1 < SIZE(s) && s[i] == '0') i++;
    return s.substr(i);
}
string mlti(string s){
    int c = 0;
    for(int i = SIZE(s) - 1; i >= 0; i--){
        int x = (s[i] - '0') * 2 + c;
        s[i] = char('0' + x % 10);
        c = x / 10;
    }
    if(c){
        s = char('0' + c) + s;
    }
    return s;
}

string rest(string s){
    int i = SIZE(s) - 1;
    while(i >= 0){
        if(s[i] > '0'){
            s[i]--;
            break;
        }else {
            s[i] = '9';
            i--;
        }
    }
    return limpio(s);
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t, m;
    cin >> t >> m;
    vi primos;
    for(int i = 2; SIZE(primos) < t; i++){
        if(primo(i)){
            primos.pb(i);
        }
    }
    vvi base(t, vi(t, 0));
    vi visi(t, 0);
    int difi = 0;
    fore(i, m){
        int x;
        cin >> x;
        vi v(t, 0);
        fore(j, t){
            int c =0;
            while(x % primos[j] == 0){
                x /= primos[j];
                c ^= 1;
            }
            v[j] = c;
        }
        fore(j, t){
            if(v[j] == 0) continue;
            if(visi[j]){
                fore(k, t){
                    v[k] ^= base[j][k];
                }
            }else{
                base[j] = v;
                visi[j] = 1;
                difi++;
                break;
            }
        }
    }
    int libres = m - difi;
    string res = "1";
    fore(i, libres){
        res = mlti(res);
    }
    res = rest(res); 
    cout << res << endl;

}
