/**
 * Author: Alan Choque / lounger
 * Task: $(PROBLEM)
 * Date: $(DATE)
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <cctype>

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

vi orden(int n, string k){
    vi usado(n, 0), res;
    int dir = 0;
    for(char ch : k){
        int d = ch - 'a' + 2;
        vector<int> pos;
        if(dir == 0){
            for(int i = 0; i < n; i++) if(!usado[i]) pos.pb(i);
        }else{
            for(int i = n - 1; i >= 0; i--) if(!usado[i]) pos.pb(i);
        }
        for(int i = d - 1; i < (int)pos.size(); i += d){
            res.pb(pos[i]);
            usado[pos[i]] = 1;
        }
        dir ^= 1;
        if(SIZE(res) == n) break;
    }
    if(SIZE(res) < n){
        if(dir == 0){
            for(int i = 0; i < n; i++) if(!usado[i]) res.push_back(i), usado[i] = 1;
        }else{
            for(int i = n - 1; i >= 0; i--) if(!usado[i]) res.push_back(i), usado[i] = 1;
        }
    }
    return res;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    char t;
    string k;
    cin >>t >> k;
    string s;
    getline(cin, s);
    getline(cin, s);
    if(t == 'E'){
        string p;
        for(char ch : s){
            if(isalpha((unsigned char)ch)) p.pb(tolower((unsigned char)ch));
        }
        vi ord = orden(SIZE(p), k);
        string c(SIZE(p), '?');
        fore(i, SIZE(p)){
            c[ord[i]] = p[i];
        }
        cout << c << endl;
    }else{
        vi ord = orden(SIZE(s), k);
        string p;
        for(int x : ord){
            p.pb(s[x]);
        }
        cout << p << endl;
    }
}

