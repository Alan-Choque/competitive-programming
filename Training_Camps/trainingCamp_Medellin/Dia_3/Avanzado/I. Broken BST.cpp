/**
 * Author: Alan Choque / lounger
 * Task: I. Broken BST
 * Date: 7/2/2026 4:37:47 PM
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
    vl val(n + 1);
    vi izq(n + 1), der(n + 1);
    vi hijo(n + 1, 0);
    for(int i = 1; i <= n; i++){
        cin >> val[i] >> izq[i] >> der[i];
        if(izq[i] != -1) hijo[izq[i]] = 1;
        if(der[i] != -1) hijo[der[i]] = 1;
    }
    int root = 1;
    for(int i = 1; i <= n; i++){
        if(!hijo[i]){
            root = i;
            break;
        }
    }
    set<ll> bueno;
    const ll INF = (ll)4e18;
    stack<tuple<int, ll, ll>> p;
    p.push({root, -INF, INF});
    while(!p.empty()){
        auto [u, mn, mx] = p.top();
        p.pop();
        if(mn < val[u] && val[u] < mx){
            bueno.insert(val[u]);
        }
        if(izq[u] != -1){
            p.push({izq[u], mn, min(mx, val[u])});
        }
        if(der[u] != -1){
            p.push({der[u], max(mn, val[u]), mx});
        }
    }
    int res = 0;
    for(int i = 1; i <= n; i++){
        if(!bueno.count(val[i])){
            res++;  
        }
    }
    cout << res << endl;
}
