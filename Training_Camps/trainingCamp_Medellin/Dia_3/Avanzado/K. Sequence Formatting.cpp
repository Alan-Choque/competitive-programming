/**
 * Author: Alan Choque / lounger
 * Task: K. Sequence Formatting
 * Date: 7/2/2026 3:52:11 PM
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

int tipo(string s){
    if(s == ",") return 1;
    if(s == "...") return 2;
    return 0;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    string s;
    getline(cin, s);
    vector<string> toma;
    for(int i = 0; i < SIZE(s);){
        if(s[i] == ' '){
            i++;
        }else if(isdigit(s[i])){
            string num = "";
            while(i < SIZE(s) && isdigit(s[i])){
                num += s[i];
                i++;
            }
            toma.pb(num);
        }else if(s[i] == ','){
            toma.pb(",");
            i++;
        }else{
            toma.pb("...");
            i+=3;
        }
    }
    string res = "";
    fore(i, SIZE(toma)){
        if(i > 0){
            int ant = tipo(toma[i - 1]);
            int act = tipo(toma[i]);
            if(ant == 1 || act == 2 || (ant == 0 && act == 0)){
                res += ' ';
            }
        }
        res += toma[i];
    }
    cout << res << endl;
}
