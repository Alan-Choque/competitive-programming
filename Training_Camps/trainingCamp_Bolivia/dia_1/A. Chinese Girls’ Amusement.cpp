/**
 * Author: Alan Choque / lounger
 * Task: A. Chinese Girls’ Amusement
 * Date: 7/6/2026 2:35:00 PM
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

string limpio(string s){
    int i = 0;
    while(i + 1 < SIZE(s) && s[i] == '0') i++;
    return s.substr(i);
}

string divi(string s){
    string res;
    int c = 0;
    for(char ca : s){
        int x = c    * 10 + (ca - '0');
        res += char('0' + x / 2);
        c = x % 2;
    }
    return limpio(res);
}

string sub(string s, int x){
    int i = SIZE(s) - 1;
    while(x > 0){
        int d = s[i] - '0';
        if(d >= x){
            s[i] = char('0' + d - x);
            x = 0;
        }else{
            s[i] = char('0' + d + 10 - x);
            x = 1;
            i--;
        }
    }
    return limpio(s);
    
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    freopen("china.in", "r", stdin);
    freopen("china.out", "w", stdout);
    string n;
    cin >> n;
    int ulti = n.back() - '0';
    if(ulti % 2 == 1){
        cout << divi(n) << endl;
    }else{
        string h = divi(n);
        int ultih = h.back() - '0';
        if(ultih % 2 == 0){
            cout << sub(h, 1) << endl;
        }else{
            cout << sub(h, 2) << endl;
        }
    }

}
