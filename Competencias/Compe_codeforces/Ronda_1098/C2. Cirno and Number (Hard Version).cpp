/**
 * Author: Alan Choque / lounger
 * Task: C2. Cirno and Number (Hard Version)
 * Date: 5/16/2026 11:39:49 AM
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
using i128 = __int128_t;

i128 valor(string s){
    i128 num = 0;
    for(char c : s){
        num = num * 10 + (c - '0');
    }
    return num;
}

void imprimir(i128 x){
    if(x == 0){
        cout << 0;
        return;
    }
    string s = "";
    while(x > 0){
        s += char('0' + x % 10);
        x /= 10;
    }
    reverse(s.begin(), s.end());
    cout << s;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        ll a;
        int n;
        cin >> a >> n;
        vi d(n);
        in(d);
        string s = to_string(a);
        int m = SIZE(s);
        i128 A = a;
        i128 ans = (i128)1 << 120;
        auto add = [&](string x){
            if(x.empty()) return;
            if(SIZE(x) > 1 && x[0] == '0') return;

            i128 val = valor(x);
            i128 diff = A > val ? A - val : val - A;

            ans = min(ans, diff);
        };
        for(int x : d){
            add(string(1, char('0' + x)));
        }
        if(m > 1){
            int l = m - 1;
            if(l == 1 || d.back() != 0){
                string x(l, char('0' + d.back()));
                add(x);
            }
        }
        int primero = -1;
        for(int x : d){
            if(x != 0){
                primero = x;
                break;
            }
        }
        if(primero != -1){
            string x = "";
            x += char('0' + primero);
            for(int i = 1; i <= m; i++){
                x += char('0' + d[0]);
            }
            add(x);
        }
        string pref = "";
        fore(i, m){
            int act = s[i] - '0';
            for(int x : d){
                if(i == 0 && m > 1 && x == 0) continue;
                if(x == act) continue;
                string aux = pref + char('0' + x);
                if(x < act){
                    while(SIZE(aux) < m){
                        aux += char('0' + d.back());
                    }
                }else{
                    while(SIZE(aux) < m){
                        aux += char('0' + d[0]);
                    }
                }
                add(aux);
            }
            bool ok = false;
            for(int x : d){
                if(x == act) ok = true;
            }
            if(!ok) break;
            pref += s[i];
            if(i == m - 1){
                add(pref);
            }
        }
        imprimir(ans);
        cout << "\n";
    }
}
