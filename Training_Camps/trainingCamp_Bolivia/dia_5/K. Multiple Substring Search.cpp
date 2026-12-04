/**
 * Author: Alan Choque / lounger
 * Task: K. Multiple Substring Search
 * Date: 7/10/2026 3:14:26 PM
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
				}
				else {
					go[u][c] = u == 0 ? 0 : go[suf[u]][c];
				}
			}
		}
	}
    void procesa(const string &t){
        int estado = 0;
        for(char ch : t){
            estado = go[estado][ch - 'a'];
            freq[estado]++;
        }
    }
    void propraga(){
        for(int i = SIZE(by_level) - 1; i > 0; i--){
            int u = by_level[i];
            freq[suf[u]] += freq[u];
        }
    }
};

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
    vector<string> S(n);
    in(S);
    vi f(n);
	for (int i = 0; i < n; i++) {
		f[i] = Solver.insert(S[i]);
	}
	Solver.build();
    string T;
    cin >> T;
    Solver.procesa(T);
    Solver.propraga();
	int p = 0;
	for (int i = 0; i < n; i++) {
	    if(Solver.freq[f[i]] >= 1) cout << "YES\n";
        else cout << "NO\n";
    }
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
