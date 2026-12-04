/**
 * Author: Alan Choque / lounger
 * Task: $(PROBLEM)
 * Date: $(DATE)
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>

using namespace std;

#define ll long long
#define pb push_back
#define mp make_pair
#define ff prim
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

const int MAXN = 99999;

int ok(int a, const string &s){
    if(a < 1 || a > MAXN) return -1;
    int pos = 0;
    int cur = a;
    int falta= -1;
    while(pos < (int)s.size()){
        if(cur > MAXN)
            return -1;
        string num = to_string(cur);
        if(pos + (int)num.size() <= (int)s.size() &&
           s.compare(pos, num.size(), num) == 0){
            pos += num.size();
            cur++;
        }
        else{
            if(falta!= -1)
                return -1;
            falta= cur;
            cur++;
        }
    }
    int b;
    if(falta== -1){
        falta= cur;
        b = cur;
    }
    else{
        b = cur - 1;
    }
    if(b > MAXN || a >= b)
        return -1;
    return falta;
}

int main(){
    ios_base::sync_with_stdio(false);
    int t;
    cin >> t;
    while(t--){
        string s;
        cin >> s;
        set<int> posres;
        for(int tam = 1; tam <= 5 && tam <= SIZE(s); tam++){
            int x = stoi(s.substr(0, tam));
            int res = ok(x, s);
            if(res != -1)
                posres.insert(res);
            res = ok(x - 1, s);
            if(res != -1)
                posres.insert(res);
        }
        cout << posres.size() << '\n';
        bool prim = true;
        for(int x : posres){
            if(!prim)
                cout << ' ';
            cout << x;
            prim = false;
        }
        cout << '\n';
    }
}

