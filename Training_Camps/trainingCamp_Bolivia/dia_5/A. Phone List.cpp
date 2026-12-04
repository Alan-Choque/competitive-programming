/**
 * Author: Alan Choque / lounger
 * Task: A. Phone List
 * Date: 7/10/2026 2:56:30 PM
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

template<int E = 10>
struct AhoCorasick {
    int nodes;
    vector<bool> terminal;
    vector<array<int, E>> go;
    AhoCorasick() {
        nodes = 0;
        add_node();
    }
    void add_node() {
        go.pb({});
        terminal.pb(false);
        nodes++;
    }
    bool insert(const string &s) {
        int pos = 0;
        bool conte = false;
        for (char ch : s) {
            int c = ch - '0';
            if (go[pos][c] == 0) {
                go[pos][c] = nodes;
                add_node();
                conte = true;
            }
            pos = go[pos][c];
            if(terminal[pos]) return false;
        }
        terminal[pos] = true;
        return conte;
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n;
        cin >> n;
        AhoCorasick<10> Solver;
        bool ok = true;
        fore(i, n){
            string s;
            cin >> s;
            if(ok) ok = Solver.insert(s);
        }
        if(ok) cout << "YES\n";
        else cout << "NO\n";
    }
}
