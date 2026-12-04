/**
 * Author: Alan Choque / lounger
 * Task: H. Don’t Ever Ask a Girl for her Codeforces Account
 * Date: 7/14/2026 4:34:12 PM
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
        int n, a, b;
        cin >> n >> a >> b;
        vvi g(n + 1, vi());
        for(int i = 0; i < n - 1; i++){
            int u, v;
            cin >>u >> v;
            g[u].pb(v);
            g[v].pb(u);
        }
        vi padre(n + 1, - 1);
        padre[a] = 0;
        queue<int> q;
        q.push(a);
        while(!q.empty()){
            int u = q.front();
            q.pop();
            for(int v : g[u]){
                if(padre[v] != -1) continue;
                padre[v] = u;
                q.push(v);
            }
        }
        vi camino;
        for(int i = b; i != 0; i = padre[i]){
            camino.pb(i);
            if(i == a) break;
        }
        vector<bool>  encami(n + 1, false);
        reverse(all(camino));
        for(int nodo : camino){
            encami[nodo] = true;
        }
        vl gc(SIZE(camino), 0);
        for(int i =0 ; i < SIZE(camino); i++){
            int r = camino[i];
            ll c = 1;
            for(int vecino : g[r]){
                if(encami[vecino]) continue;
                stack<pair<int, int>> st;
                st.push({vecino,r});
                while(!st.empty()){
                    auto [u, p] = st.top();
                    st.pop();
                    c++;
                    for(int v : g[u]){
                        if(v == p || encami[v]){
                            continue;
                        }
                        st.push({v, u});
                    }
                }
            }
            gc[i] = c;           
        }
        ll res = 0 ;
        ll s = 0;
        for(int i = SIZE(gc) - 1; i >= 0; i--){
            res += gc[i] * s;
            s += gc[i];
        }
        cout << res << endl;

    }
}
