/**
 * Author: Alan Choque / lounger
 * Task: C. Test
 * Date: 7/30/2026 1:45:35 PM
 * "Code beyond limits, Road to World Finals."
 */
#include <algorithm>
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

vi kpi(string &s){
    int n = SIZE(s);
    vi pi(n, 0);
    for(int i = 1; i < n; i++){
        int j = pi[i - 1];
        while(j > 0 && s[i] != s[j]){
            j = pi[j - 1];
        }
        if(s[i] == s[j]){
            j++;
        }
        pi[i] = j;
    }
    return pi;
}

string fun(string &a, string &b){
    if(a.find(b) != string::npos){
        return a;
    }
    string temp = b + "#" + a;
    vi pi = kpi(temp);
    int over = pi.back();
    return a + b.substr(over);
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    vector<string> s(3);
    cin >> s[0] >> s[1] >> s[2];
    sort(all(s));
    int mini = 2e9;
    do{
        string res = fun(s[0], s[1]);
        res = fun(res, s[2]);
        mini = min(mini, SIZE(res));
    }while(next_permutation(all(s)));
    cout << mini << endl;
}
