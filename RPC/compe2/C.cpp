/**
 * Author: Alan Choque / zoryn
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
    ll r, c;
    cin >> r >> c;
    string s;
    cin >> s;
    /*
    vl corr;
    ll cont = 1;
    for(int i = 1; i < (int)s.length(); i++){
        if(s[i] == s[i + 1]) cont++;
        else{
            corr.pb(cont);
            cont = 1;
        }
    }
    ll res = 0;
    for(int i = 0; i + 1 < SIZE(corr); i++){
        res += min(corr[i], corr[i + 1]);
    }*/
    //cout << res << endl;
    int re = 0, i = 0;
    int rd = 0, iz = 0;
    for(char ch : s){
        if(ch == 'R'){
            re++;
            if(i > 0){
                i--;
                iz++;
            }
        }else{
            i++;
            if(re > 0){
                re--;
                rd++;
            }
        }
    }
    cout << iz + rd << endl;
}
