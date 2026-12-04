/**
 * Author: Alan Choque / lounger
 * Task: N. Sub-trie-val
 * Date: 7/10/2026 5:49:35 PM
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

template<int E = 26> // E = Alfabeto
struct AhoCorasick {
	int nodes;
	vector<int> suf;
	vector<int> freq;
	vector<int> by_level;
	vector<bool> terminal;
    vi match;
	vector<array<int, E>> go;
	
	AhoCorasick() {
		add_node();
		nodes = 1;
	}
	
	void add_node() {
		terminal.emplace_back();
		suf.emplace_back();
		go.emplace_back();
		freq.emplace_back();
        match.pb(0);
	}
	
	int insert(string &s) {
		int pos = 0;
		for (char ch : s) {
			int c = ch - 'a';
			if (go[pos][c] == 0) {
				go[pos][c] = nodes++;
				add_node();
			}
			pos = go[pos][c];
		}
        match[pos]++;
		return pos;
	}
	
	void build() {
		queue<int> Q;
		Q.emplace(0);
		while (not Q.empty()) {
			int u = Q.front(); Q.pop();
			by_level.emplace_back(u);
			for (int c = 0; c < E; ++c) {
				if (go[u][c]) {
					int v = go[u][c];
					Q.emplace(v);
					suf[v] = u == 0 ? 0 : go[suf[u]][c];
                    match[v] += match[suf[v]];
				}
				else {
					go[u][c] = u == 0 ? 0 : go[suf[u]][c];
				}
			}
		}
	}
};

const int MAXI = 1000005;
vector<pair<int, char>> tt[MAXI];
ll totalocu = 0;
AhoCorasick<26> ac;
void dfs(int u, int estado){
    totalocu += ac.match[estado];
    for(auto e : tt[u]){
        int v = e.ff;
        char ch = e.ss;
        int nt = ac.go[estado][ch - 'a'];
        dfs(v, nt);
    }
}
// Para existencia
/*
template<int E = 26> // E = Alfabeto
struct AhoCorasick {
	int nodes;
	vector<int> suf;
	vector<int> super;
	vector<bool> terminal;
	vector<array<int, E>> go;
	
	AhoCorasick() {
		add_node();
		nodes = 1;
	}
	
	void add_node() {
		terminal.emplace_back();
		suf.emplace_back();
		go.emplace_back();	super.emplace_back();
	}
	
	void insert(string &s) {
		int pos = 0;
		for (char ch : s) {
			int c = ch - 'a';
			if (go[pos][c] == 0) {
				go[pos][c] = nodes++;
				add_node();
			}
			pos = go[pos][c];
		}
		terminal[pos] = true;
	}
	
	void build() {
		queue<int> Q;
		Q.emplace(0);
		while (not Q.empty()) {
			int u = Q.front(); Q.pop();
			super[u] = (suf[u] == 0 or terminal[suf[u]] ? suf[u] : super[suf[u]]);
			for (int c = 0; c < E; ++c) {
				if (go[u][c]) {
					int v = go[u][c];
					Q.emplace(v);
					suf[v] = u == 0 ? 0 : go[suf[u]][c];
				}
				else {
					go[u][c] = u == 0 ? 0 : go[suf[u]][c];
				}
			}
		}
	}
};

template<int E = 26>
void mark(int u, AhoCorasick<E> &AC) {
	if (u == 0) return;
	mark(AC.super[u], AC);
	if (AC.terminal[u]) {
		cout << "El nodo " << u << " ocurre como subcadena" << endl;
		AC.terminal[u] = false;
	}
	AC.super[u] = 0;
}
*/
int main() {
	cin.tie(0) -> sync_with_stdio(false);
	AhoCorasick<26> Solver;
    int n;
    cin >> n;
	for(int i = 1; i <= n; i++){
        int k;
        cin >> k;
        fore(j, k){
            int v; char c;
            cin >> v >> c;
            tt[i].pb({v, c});
        }
    }
    int m;
    cin >> m;
    fore(i, m){
        string s;
        cin >> s;
        ac.insert(s);
    }
    ac.build();
    dfs(1, 0);
    cout << totalocu << endl;
    /*
	for (int i = (int)Solver.by_level.size() - 1; i > 0; --i) {
		int x = Solver.by_level[i];
		Solver.freq[Solver.suf[x]] += Solver.freq[x];
	}
	for (int i = 0; i < Solver.nodes; ++i) {
		cout << "El nodo " << i << " ocurre " << Solver.freq[i] << " veces" << endl;
	}
		*/
	return 0;
}


