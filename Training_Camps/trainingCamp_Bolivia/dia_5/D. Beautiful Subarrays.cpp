/**
 * Author: Alan Choque / lounger
 * Task: D. Beautiful Subarrays
 * Date: 7/10/2026 6:19:22 PM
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

    void insert(int x) {
        int pos = 0;
        for (int i = 29; i >= 0; i--) {
            int c = (x >> i) & 1;
            if (go[pos][c] == 0) {
                go[pos][c] = nodes;
                add_node();
            }
            pos = go[pos][c];
            cnt[pos]++;
        }
    }
    int query(int x, int k){
        int pos = 0;
        ll res = 0;
        for(int i = 29; i >= 0; i--){
            if(pos == 0 && i != 29) break;
            int bitx = (x >> i) & 1;
            int bitk = (k >> i) & 1;
            if(bitk == 1){
                pos = go[pos][1 - bitx];
            }else{
                int b1 = go[pos][1 - bitx];
                if(b1 != 0){
                    res += cnt[b1];
                }
                pos = go[pos][bitx];
            }
        }
        if(pos != 0) res += cnt[pos];
        return res;
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, k;
    cin >> n >> k;
    Trie<2> trie;
    ll res = 0;
    int pref = 0;
    trie.insert(0);
    fore(i, n){
        int a;
        cin >> a;
        pref ^= a;
        res += trie.query(pref, k);
        trie.insert(pref);
    }
    cout << res << endl;
}

