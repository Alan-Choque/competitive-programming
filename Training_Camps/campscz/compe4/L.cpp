/**
 * Author: Alan Choque / lounger
 * Task: L - Message Route
 * Date: 5/28/2026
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
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vvi g(n);
    fore(i, m){
        int a, b;
        cin >> a >> b;
        a--; b--;
        g[a].pb(b);
        g[b].pb(a);
    }
    vi pa(n, -1);
    queue<int> q;
    q.push(0);
    pa[0] = 0;
    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(auto v: g[u]){
            if(pa[v] == -1){
                pa[v] = u;
                q.push(v);
            }
        }
    }
    if(pa[n - 1] == -1){
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    vi cam;
    int act = n - 1;
    while(act != 0){
        cam.pb(act);
        act = pa[act];
    }
    cam.pb(0);
    reverse(all(cam));
    cout << SIZE(cam) << endl;
    for(auto x : cam){
        cout << x + 1 << " ";
    }
    cout << endl;
    return 0;
}
