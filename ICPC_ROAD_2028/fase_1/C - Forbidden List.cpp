/**
 * Author: Alan Choque / lounger
 * Task: C - Forbidden List
 * Date: 9/23/2026 6:35:32 PM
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
    int x, n;
    cin >> x >> n;
    set<int> a;
    vector<bool> vis(101,false);
    int maxi = -1;
    fore(i, n){
        int x; cin >> x;
        a.insert(x);
        maxi = max(maxi, x);
    }
    if(n == 0){
        cout << x << endl;
        return 0;
    }
    int res = 0, valor = INT_MAX;
    for(int i = 0; i <= 101; i++){
        if(!a.count(i)){
            if(abs(x - i) < valor){
                res = i;
                valor = abs(x - i);
            }
        }
    }
    cout << res << endl;
}
