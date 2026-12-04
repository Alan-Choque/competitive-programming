/**
 * Author: Alan Choque / lounger
 * Task: C. Vasiliy's Multiset
 * Date: 7/10/2026 6:11:49 PM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <cmath>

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
struct Trie {
    int nodes;
    vector<array<int, E>> go;
    vi cnt;

    Trie() {
        nodes = 0;
        add_node(); // raíz = nodo 0
    }

    void add_node() {
        go.push_back({});
        cnt.pb(0);
        nodes++;
    }

    void insert(int x, int delta) {
        int pos = 0;
        for (int i = 29; i >= 0; i--) {
            int c = (x >> i) & 1;
            if (go[pos][c] == 0) {
                go[pos][c] = nodes;
                add_node();
            }
            pos = go[pos][c];
            cnt[pos] += delta;
        }
    }
    int query(int x){
        int pos = 0;
        int res = 0;
        for(int i = 29; i >= 0; i--){
            int c = (x >> i) & 1;
            int opp = 1 - c;
            if(go[pos][opp] != 0 && cnt[go[pos][opp]] > 0){
                res |= (1 << i);
                pos = go[pos][opp];
            }else{
                pos = go[pos][c];
            }
        }
        return res;
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int q;
    cin >> q;
    Trie<2> trie;
    trie.insert(0, 1);
    while(q--){
        char t; int x;
        cin >> t >> x;
        if(t == '+') trie.insert(x, 1);
        else if(t == '-') trie.insert(x, -1);
        else cout << trie.query(x) << endl;
    }
}
