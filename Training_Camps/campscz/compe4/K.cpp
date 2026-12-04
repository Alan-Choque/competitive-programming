/**
 * Author: Alan Choque / lounger
 * Task: K - Hamiltonian Flights
 * Date: 5/28/2026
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

const int MOD = 1e9 + 7;

int n, m;
vector<vector<int>> g;
vector<bool> visi;
long long total = 0;

void hami(int u, int visicnt) {
    if (u == n - 1) {
        if (visicnt == n) {
            total = (total + 1) % MOD;
        }
        return;
    }

    for (int v : g[u]) {
        if (!visi[v]) {
            visi[v] = true;
            hami(v, visicnt + 1);
            visi[v] = false;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    g.resize(n);
    visi.assign(n, false);
    for (int i = 0; i < m; i++) {
        int a, b;
        cin >> a >> b;
        a--; b--;
        g[a].push_back(b);
    }
    visi[0] = true;
    hami(0, 1);
    cout << total << '\n';
    return 0;
}

