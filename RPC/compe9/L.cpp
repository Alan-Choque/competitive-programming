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
    int n, a, b;
    cin >> n >> a >> b;
    bool ok1 = false, ok2 = false;
    fore(i, n - 1){
        int x;
        cin >> x;
        if(x == a) ok1 = 1;
        if(x == b) ok2 = 1;
    }
    if(ok1 & ok2){
        for(int i = a; i <= b; i++){
            if(i != a) cout << " ";
            cout << i;
        }
        cout << endl;
    }else if(ok1){
        cout << b << endl;
    }else if(ok2){
        cout << a << endl;
    }else{
        if(a == b){
            cout << a << endl;
        }else{
            cout << -1 << endl;
        }
    }
}
