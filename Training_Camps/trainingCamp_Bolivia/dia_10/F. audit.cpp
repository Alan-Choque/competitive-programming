/**
 * Author: Alan Choque / lounger
 * Task: F. audit
 * Date: 7/17/2026 4:34:51 PM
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

struct Nodo {
    int izq, der, cnt;
};

const int MAXN = 100000 + 5;
const int MAXNN = 2000005;

Nodo st[MAXNN];
int root[MAXN];
int nodos = 0;

int update(int prev, int l, int r, int pos) {
    int act = ++nodos;
    st[act] = st[prev];
    st[act].cnt++;
    if(l == r) return act;
    int mid = (l + r) / 2;
    if(pos <= mid)
        st[act].izq = update(st[prev].izq, l, mid, pos);
    else
        st[act].der = update(st[prev].der, mid + 1, r, pos);
    return act;
}

int xd(int izq, int der, int l, int r, int k) {
    if(l == r) return l;
    int cantIzq = st[st[der].izq].cnt - st[st[izq].izq].cnt;
    int mid = (l + r) / 2;
    if(k <= cantIzq)
        return xd(st[izq].izq,st[der].izq,l, mid, k);
    return xd(st[izq].der, st[der].der, mid + 1, r, k - cantIzq);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    int L[2];
    cin >> L[0] >> L[1];
    vi a(n + 1);
    vi vals;
    for(int i = 1; i <= n; i++) {
        cin >> a[i];
        vals.pb(a[i]);
    }
    sort(all(vals));
    vals.erase(unique(all(vals)), vals.end());
    int m = vals.size();
    for(int i = 1; i <= n; i++) {
        int pos = lower_bound(all(vals), a[i]) - vals.begin() + 1;
        root[i] = update(root[i - 1], 1, m, pos);
    }
    while(q--) {
        int tipo, ini, k;
        cin >> tipo >> ini >> k;
        int tam = L[tipo - 1];
        int fin = ini + tam - 1;
        int posMin = xd(root[ini - 1], root[fin], 1, m, 1);
        int posK = xd(root[ini - 1], root[fin], 1, m, k);
        int posMax = xd(root[ini - 1], root[fin], 1, m, tam);
        cout << vals[posMin - 1] << ' ' << vals[posK - 1] << ' ' << vals[posMax - 1] << '\n';
    }
    return 0;
}
