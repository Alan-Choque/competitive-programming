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
    int n, m;
    cin >> n >> m;
    vvi g(n);
    fore(i, m){
        int u, v;
        cin >> u >> v;
        u--; v--;
        g[u].pb(v);
        g[v].pb(u);
    }
    vi dist1(n, -1);
    vi dist2(n, -1);
    queue<int> q;
    q.push(0);
    dist1[0] = 0;
    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(int v : g[u]){
            if(dist1[v] == -1){
                dist1[v] = dist1[u] + 1;
                q.push(v);
            }
        }
    }
    q.push(n -1);
    dist2[n - 1] = 0;
    while(!q.empty()){
        int u = q.front();
        q.pop();
        for(int v : g[u]){
            if(dist2[v] == -1){
                dist2[v] = dist2[u] + 1;
                q.push(v);
            }
        }
    }
    int mini = dist1[n - 1];
    bool ok = false;
    if(mini != -1){
        for(int u = 0; u < n; u++){
            for(int v : g[u]){
                if(dist1[u] == dist1[v]){
                    if(dist1[u] + dist2[u] == mini || dist1[v] + dist2[v] == mini){
                        ok = true;
                        break;
                    }
                }
            }
            if(ok) break;
        }
    }
    if(ok){
        cout << "possible\n";
    }else{
        cout << "impossible\n";
    }
}
