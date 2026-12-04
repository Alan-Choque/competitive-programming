/**
 * Author: Alan Choque / lounger
 * Task: C. Andrew and Taxi
 * Date: 7/29/2026 4:08:37 PM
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
#define out(v) for(auto &i : v) cout << i << " "
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)  
#define SIZE(v) (int)v.size()

struct Arista{
    int u, v, c;
};

int n, m;
vector<Arista> aristas;

bool ok(int x, vi &pos){
    vvi g(n);
    vi indeg(n, 0);
    for(auto [u,v,c] : aristas){
        if(c > x){
            g[u].pb(v);
            indeg[v]++;
        }
    }
    queue<int> q;
    fore(i, n){
        if(indeg[i] == 0){
            q.push(i);
        }
    }
    int cnt = 0;
    while(!q.empty()){
        int u = q.front();
        q.pop();
        pos[u] = cnt++;
        for(int v : g[u]){
            indeg[v]--;
            if(indeg[v] == 0){
                q.push(v);
            }
        }
    }
    return cnt == n;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> m;
    aristas.resize(m);
    fore(i, m){
        cin >> aristas[i].u >> aristas[i].v >> aristas[i].c;
        aristas[i].u--;
        aristas[i].v--;
    }
    int l = 0;
    int r = 1e9;
    while(l < r){
        int mid = l + ((r - l) >> 1);
        vi pos(n);
        if(ok(mid, pos)){
            r = mid;
        }else{
            l = mid + 1;
        }
    }
    int x = l;
    vi pos(n);
    ok(x, pos);
    vi res;
    fore(i, m){
        int u = aristas[i].u;
        int v = aristas[i].v;
        int c = aristas[i].c;
        if(c <= x && pos[u] > pos[v]){
            res.pb(i  +1);
        }
    }
    cout << x << " " << SIZE(res) << endl;
    out(res);
    cout << endl;
}
