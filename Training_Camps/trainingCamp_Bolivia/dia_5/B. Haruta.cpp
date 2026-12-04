/**
 * Author: Alan Choque / lounger
 * Task: B. Haruta
 * Date: 7/10/2026 4:10:33 PM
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
    vi cnt;
    AhoCorasick() {
        nodes = 0;
        add_node();
    }
    void add_node() {
        go.pb({});
        cnt.pb(0);
        nodes++;
    }
    void insert(const string &s) {
        int pos = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (go[pos][c] == 0) {
                go[pos][c] = nodes;
                add_node();
            }
            pos = go[pos][c];
            cnt[pos]++;
        }
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    AhoCorasick<26> Solver;
    fore(i, n){
        string s;
        cin >> s;
        Solver.insert(s);
    }
    ll res = 0;
    for(int i = 1; i < Solver.nodes; i++){
        ll c = Solver.cnt[i];
        res += (c * (c - 1LL)) / 2LL;
    }
    cout << res << endl;
}

