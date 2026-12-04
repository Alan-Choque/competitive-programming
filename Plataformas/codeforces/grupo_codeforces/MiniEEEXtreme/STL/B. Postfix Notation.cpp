/**
 * Author: Alan Choque / lounger
 * Task: B. Postfix Notation
 * Date: 7/21/2026 10:08:38 PM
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
#define in(v) for(auto &i : v) cin >> i
#define out(v) for(auto &i : v) cout << i << " "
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
    stack<ll> p;
    int res = 0;
    fore(i, t){
        string s;
        cin >> s;
        if(s == "+" || s == "-" || s == "*" || s == "/"){
            if(SIZE(p) < 2) continue;
            ll b = p.top(); p.pop();
            ll a = p.top(); p.pop();
            if(s == "+"){
                p.push(a + b);
            }else if(s == "-"){
                p.push(a - b);
            }else if(s == "*"){
                p.push(a * b);
            }else{
                p.push(a / b);
            }
        }else{
            p.push(stoll(s));
        }
    }
    if(!p.empty()){
        cout << p.top() << endl;
    }else{
        cout << 0 << endl;
    }
}
