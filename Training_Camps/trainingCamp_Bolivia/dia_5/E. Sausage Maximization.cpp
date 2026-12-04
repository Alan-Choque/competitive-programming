/**
 * Author: Alan Choque / lounger
 * Task: E. Sausage Maximization
 * Date: 7/10/2026 6:30:52 PM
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
        nodes++;
    }

    void insert(ll x) {
        int pos = 0;
        for (int i = 40; i >= 0; i--) {
            int c = (x >> i) & 1LL;
            if (go[pos][c] == 0) {
                go[pos][c] = nodes;
                add_node();
            }
            pos = go[pos][c];
        }
    }
    ll query(ll x){
        int pos = 0;
        ll res = 0;
        for(int i = 40; i >= 0; i--){
            int c = (x >> i) & 1LL;
            int opp = 1 - c;
            if(go[pos][opp]!=0){
                res |= (1LL << i);
                pos = go[pos][opp];
            }else{
                pos = go[pos][c];
            }
        }
        return res;
    }
    void clear(){
        nodes = 0;
        go.clear();
        add_node();
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    vl a(n + 1);
    for(int i = 1; i <= n; i++){
        cin >> a[i];
    }
    vl sufxor(n + 2);
    for(int i = n; i >= 1; i--){
        sufxor[i] = sufxor[i + 1] ^ a[i];
    }
    vl prefxor(n + 1);
    for(int i = 1; i <= n; i++){
        prefxor[i] = prefxor[i - 1] ^ a[i];
    }
    Trie<2> trie;
    ll res = 0;
    trie.insert(sufxor[n + 1]);
    res = max(res, trie.query(prefxor[n]));
    for(int i = n; i >= 1; i--){
        trie.insert(sufxor[i]);
        res = max(res, trie.query(prefxor[i - 1]));
    }
    cout << res << endl;
}


