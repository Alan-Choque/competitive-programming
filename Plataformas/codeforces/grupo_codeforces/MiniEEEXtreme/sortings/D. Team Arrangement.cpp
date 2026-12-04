/**
 * Author: Alan Choque / lounger
 * Task: D. Team Arrangement
 * Date: 11/3/2026 11:52:34 AM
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
    int n;
    cin >> n;
    int total = n * 3;
    vi posiciones(total);
    fore(i, total){
        int x;
        cin >> x;
        posiciones[x] = i;
    }
    vector<array<int, 3>> equipos(n);
    vi equiposde(n);
    fore(i, n){
        for(int &x : equipos[i]){
            cin >> x;
            equiposde[x] = i;
        }
    }
    int k;
    cin >> k;
    int t = equiposde[k];
    int capitan = equipos[t][0];
    int limite = 0;
    for(int x : equipos[t]){
        if(posiciones[x] < posiciones[capitan]){
            capitan = x;
        }
        if(x != k) limite = max(limite, x);
    }
    vi res;
    vector<bool> visited(n, false);
    if(capitan == k){
        for(int i = 0; i < limite; i++){
            if(i != k && equiposde[i] <= t){
                res.pb(i);
                visited[i] = true;
            }
        }
    }
    fore(i, total){
        if(i != k && !visited[i]){
            res.pb(i);
        }
    }
    out(res);
}
