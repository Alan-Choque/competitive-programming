/**
 * Author: Alan Choque / lounger
 * Task: T. Diccionário Portuñol
 * Date: 7/10/2026 4:32:47 PM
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

template<int E = 26>
struct AhoCorasick {
    int nodes;
    vector<array<int, E>> go;
    vl tam;
    AhoCorasick() {
        nodes = 0;
        add_node();
    }
    void add_node() {
        go.pb({});
        tam.pb(0);
        nodes++;
    }
    int insert(const string &s) {
        int pos = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (go[pos][c] == 0) {
                go[pos][c] = nodes;
                add_node();
            }
            pos = go[pos][c];
        }
        return pos;
    }
    int dfs(int u){
        tam[u] = 1;
        for(int c = 0; c < E; ++c){
            if(go[u][c]){
                tam[u] += dfs(go[u][c]);
            }
        }
        return tam[u];
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int P, S;
    while(cin >> P >> S && (P != 0 || S != 0)){
        AhoCorasick<26> SolverP, SolverS;
        fore(i, P){
            string s;
            cin >> s;
            SolverP.insert(s);
        }
        fore(i, S){
            string s;
            cin >> s;
            reverse(all(s));
            SolverS.insert(s);
        }
        SolverS.dfs(0);
        ll pn = SolverP.nodes - 1;
        ll sn = SolverS.nodes - 1;
        ll res = pn * sn;
        vl A(26, 0);
        for(int u = 1; u < SolverP.nodes; ++u){
            for(int c = 0; c < 26; c++){
                if(SolverP.go[u][c] != 0){
                    A[c]++;
                }
            }
        }
        vl B(26, 0);
        for(int u = 1; u < SolverS.nodes; ++u){
            for(int c = 0; c < 26; c++){
                if(SolverS.go[u][c] != 0){
                    B[c]++;
                }
            }
        }
        for(int c = 0; c < 26; ++c){
            res -= A[c] * B[c];
            
        }
        cout << res << endl;
    }
}

