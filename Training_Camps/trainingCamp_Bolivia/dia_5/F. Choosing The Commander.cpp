/**
 * Author: Alan Choque / lounger
 * Task: F. Choosing The Commander
 * Date: 7/10/2026 6:46:49 PM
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
struct Trie {
    int nodes;
    vector<array<int, E>> go;
    vi cnt;

    Trie() {
        nodes = 0;
        add_node();
    }

    void add_node() {
        go.push_back({});
        cnt.pb(0);
        nodes++;
    }

    void insert(int p, int delta) {
        int pos = 0;
        for (int i = 29; i >= 0; i--) {
            int c = (p >> i) & 1;
            if (go[pos][c] == 0) {
                go[pos][c] = nodes;
                add_node();
            }
            pos = go[pos][c];
            cnt[pos] += delta;
        }
    }
    int query(int p, int l){
        int pos = 0;
        int res = 0;
        for(int i = 29; i >= 0; i--){
            if(pos == 0 && i != 29) break;
            int bitp = (p >> i) & 1;
            int bitl = (l >> i) & 1;
            if(bitl == 1){
                int b0 = go[pos][bitp];
                if(b0 != 0){
                    res += cnt[b0];
                }
                pos = go[pos][1-bitp];
            }else{
                pos = go[pos][bitp];
            }
            if(pos == 0) break;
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
    ll res = 0;
    while(q--){
        int t, p;
        cin >> t >> p;
        if(t == 1){
            trie.insert(p, 1);
        }else if(t == 2){
            trie.insert(p, -1);
        }else if(t == 3){
            int l;
            cin >> l;
            cout << trie.query(p, l) << endl;
        }
    }
}



