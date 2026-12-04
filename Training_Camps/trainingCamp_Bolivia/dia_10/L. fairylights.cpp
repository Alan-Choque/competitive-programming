/**
 * Author: Alan Choque / lounger
 * Task: L. fairylights
 * Date: 7/17/2026 4:43:34 PM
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

const ll MOD = 998244353;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while(t--) {
        int n;
        cin >> n;
        vvi g(n + 1);
        fore(i, n - 1) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
            g[v].push_back(u);
        }
        vi par(n + 1, -1);
        vi orden;
        orden.reserve(n);
        par[1] = 0;
        orden.pb(1);
        fore(i, n) {
            int u = orden[i];
            for(int v : g[u]) {
                if(v == par[u]) continue;
                par[v] = u;
                orden.pb(v);
            }
        }
        vl dp0(n + 1);
        vl dp1(n + 1);
        vl dp2(n + 1);
        foree(idx, n){
            int u = orden[idx];
            dp0[u] = 1;
            dp2[u] = 1;
            for(int v : g[u]) {
                if(par[v] != u) continue;
                dp0[u] *= (dp1[v] + dp2[v]) % MOD;
                dp0[u] %= MOD;
                dp2[u] *= dp1[v];
                dp2[u] %= MOD;
            }
            ll pref = 1;
            vi hijos;
            for(int v : g[u]) {
                if(par[v] == u)
                    hijos.push_back(v);
            }
            int cant = hijos.size();
            vl sufi(cant + 1, 1);
            foree(i, cant) {
                int v = hijos[i];
                sufi[i] =
                    sufi[i + 1] *
                    ((dp1[v] + dp2[v]) % MOD) % MOD;
            }
            dp1[u] = 0;
            fore(i, cant) {
                int v = hijos[i];
                ll formas = pref;
                formas = formas * dp0[v] % MOD;
                formas = formas * sufi[i + 1] % MOD;
                dp1[u] += formas;
                dp1[u] %= MOD;
                pref *= (dp1[v] + dp2[v]) % MOD;
                pref %= MOD;
            }
        }
        cout << (dp1[1] + dp2[1]) % MOD << '\n';
    }

    return 0;
}
