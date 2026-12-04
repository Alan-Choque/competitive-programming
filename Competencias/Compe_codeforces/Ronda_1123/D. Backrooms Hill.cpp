/**
 * Author: Alan Choque / lounger
 * Task: D. Backrooms Hill
 * Date: 9/25/2026 12:14:40 PM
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
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        vi a(n);
        in(a);
        vvi g(n);
        for(int i = 0; i + 2 < n; i++){
            g[i].pb(i + 2);
            g[i + 2].pb(i);
        }
        vi comp(n, - 1);
        int id = 0;
        fore(i, n){
            if(comp[i] != -1) continue;
            queue<int> q;
            q.push(i);
            comp[i] = id;
            while(!q.empty()){
                int u = q.front();
                q.pop();
                for(int v : g[u]){
                    if(comp[v] == -1){
                        comp[v] = id;
                        q.push(v);
                    }
                }
            }
            id++;
        }
        vi pos(n + 1);
        fore(i, n){
            pos[a[i]] = i;
        }
        bool ok = false;
        if(n % 2 == 0){
            for(int v = 1; v <= n; v += 2){
                if(comp[pos[v]] == comp[pos[v + 1]]){
                    ok = true;
                    break;
                }
            }
        }else{
            if(comp[pos[1]] != comp[0]){
                ok = false;
            }
            for(int v = 2; v < n &&  !ok; v+=2){
                if(comp[pos[v]] == comp[pos[v + 1]]){
                    ok = true;
                    break;
                }
            }
        }
        cout << (ok ? "NO" : "YES") << endl;
    }
}
