/**
 * Author: Alan Choque / lounger
 * Task: B. Complete Mirror
 * Date: 7/2/2026 5:35:03 PM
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
    vvi g(n + 1);
    fore(i, n - 1){
        int u, v;
        cin >> u >> v;
        g[u].pb(v);
        g[v].pb(u);
    }
    vi padre(n + 1, 0), orden;
    stack<int> p;
    p.push(1);
    padre[1] = -1;
    while(!p.empty()){
        int u = p.top();
        p.pop();
        orden.pb(u);
        for(int v : g[u]){
            if(v == padre[u]) continue;
            padre[v] = u;
            p.push(v);
        }
    }
    map<pii, int> ids;
    auto obtid = [&](int grado, int hijo_id){
        pii pi = {grado, hijo_id};
        if(!ids.count(pi)){
            ids[pi] = SIZE(ids) + 1;
        }
        return ids[pi];
    };
    vi ida(n + 1, 0), ide(n + 1, 0);
    vector<char> aok(n + 1, 0), eok(n + 1, 0);
    for(int pos = n - 1; pos >= 0; pos--){
        int u = orden[pos];
        bool ok = true;
        bool tiene = false;
        int comun = 0;
        for(int v : g[u]){
            if(padre[v] == u){
                if(!aok[v]){
                    ok = false;
                    break;
                }
                if(!tiene){
                    comun = ida[v];
                    tiene = true;
                }else if(comun != ida[v]){
                    ok = false;
                    break;
                }
            }
        }
        if(ok){
            aok[u] = 1;
            ida[u] = obtid(SIZE(g[u]), tiene ? comun : 0);
        }
    }
    int res = -1;
    for(int u : orden){
        vector<char> ok;
        vi id;
        vi poshijo, nodohijo;
        fore(i, SIZE(g[u])){
            int v = g[u][i];
            if(padre[v] == u){
                ok.pb(aok[v]);
                id.pb(ida[v]);
                poshijo.pb(SIZE(ok) - 1);
                nodohijo.pb(v);
            }else if(padre[u] == v){
                ok.pb(eok[u]);
                id.pb(ide[u]);
            }
        }
        int malos = 0;
        map<int, int> cnt;
        fore(i, SIZE(ok)){
            if(!ok[i]){
                malos++;
            }else{
                cnt[id[i]]++;
            }
        }
        if(malos == 0 && SIZE(cnt) <= 1){
            res = u;
            break;
        }
        auto calcular = [&](int quitar){
            int bad = malos - (ok[quitar] ? 0 : 1);
            if(bad > 0){
                return mp(false, 0);
            }
            int distintos = SIZE(cnt);
            if(ok[quitar] && cnt[id[quitar]] == 1){
                distintos--;
            }
            if(distintos > 1){
                return mp(false, 0);
            }
            if(distintos == 0){
                return mp(true, 0);
            }
            int comun = 0;
            for(auto it : cnt){
                if(ok[quitar] && it.ff == id[quitar] && it.ss == 1){
                    continue;
                }
                comun = it.ff;
                break;
            }
            return mp(true, comun);
        };
        fore(i, SIZE(nodohijo)){
            int v = nodohijo[i];
            int quitar = poshijo[i];
            auto resi = calcular(quitar);
            eok[v] = resi.ff;
            if(resi.ff){
                ide[v] = obtid(SIZE(g[u]), resi.ss);
            }
        }
    }
    cout << res << endl;
}
