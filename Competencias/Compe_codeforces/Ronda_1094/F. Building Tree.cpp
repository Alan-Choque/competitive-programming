/**
 * Author: Alan Choque / zoryn
 * Task: F. Building Tree
 * Date: 4/25/2026 10:58:58 AM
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

struct DSUMst{
    vi padre, tam;
    int componentes;
    ll costo;

    DSUMst(){}
    DSUMst(int n){
        padre.resize(n);
        tam.assign(n, 1);
        iota(all(padre), 0);
        componentes = n;
        costo = 0;
    }

    int find(int x){
        if(padre[x] == x) return x;
        return padre[x] = find(padre[x]);
    }

    bool unir(int a, int b, int w){
        a = find(a);
        b = find(b);
        if(a == b) return false;
        if(tam[a] < tam[b]) swap(a, b);
        padre[b] = a;
        tam[a] += tam[b];
        componentes--;
        costo += w;
        return true;
    }
};

struct DSURollback{
    vi padre, tam, representante;
    vector<array<int, 4>> historial;
    DSUMst *mst;
    DSURollback(){}
    DSURollback(int n, vi repInicial, DSUMst *puntero){
        padre.resize(n);
        tam.assign(n, 1);
        iota(all(padre), 0);
        representante = repInicial;
        mst = puntero;
    }

    int find(int x){
        while(padre[x] != x){
            x = padre[x];
        }
        return x;
    }

    int guardar(){
        return SIZE(historial);
    }

    void deshacer(int punto){
        while(SIZE(historial) > punto){
            auto dato = historial.back();
            historial.pop_back();
            int hijo = dato[0];
            int raiz = dato[1];
            int tamViejo = dato[2];
            int repViejo = dato[3];
            padre[hijo] = hijo;
            tam[raiz] = tamViejo;
            representante[raiz] = repViejo;
        }
    }

    void unir(int a, int b, int peso){
        int ra = find(a);
        int rb = find(b);
        if(ra == rb) return;
        if(tam[ra] < tam[rb]) swap(ra, rb);
        historial.pb({rb, ra, tam[ra], representante[ra]});
        int repA = representante[ra];
        int repB = representante[rb];
        if(repA != -1 && repB != -1){
            mst->unir(repA, repB, peso);
        }
        padre[rb] = ra;
        tam[ra] += tam[rb];
        if(representante[ra] == -1){
            representante[ra] = representante[rb];
        }
    }
};

void meterEnSegmentTree(vector<vii> &seg, int nodo, int l, int r, int ql, int qr, pii arista){
    if(ql > r || qr < l){
        return;
    }
    if(ql <= l && r <= qr){
        seg[nodo].pb(arista);
        return;
    }
    int mid = (l + r) / 2;
    meterEnSegmentTree(seg, nodo * 2, l, mid, ql, qr, arista);
    meterEnSegmentTree(seg, nodo * 2 + 1, mid + 1, r, ql, qr, arista);
}

void recorrerPesos(vector<vii> &seg, int nodo, int l, int r, DSURollback &dsu, DSUMst &mst){
    int punto = dsu.guardar();
    for(auto arista : seg[nodo]){
        if(mst.componentes == 1){
            break;
        }
        int u = arista.ff;
        int v = arista.ss;
        dsu.unir(u, v, l);
    }
    if(l != r && mst.componentes > 1){
        int mid = (l + r) / 2;
        recorrerPesos(seg, nodo * 2, l, mid, dsu, mst);
        recorrerPesos(seg, nodo * 2 + 1, mid + 1, r, dsu, mst);
    }
    dsu.deshacer(punto);
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t;
    cin >> t;
    while(t--){
        int n, m, q;
        cin >> n >> m >> q;
        vector<array<int, 3>> aristas;
        fore(i, m){
            int u, v, w;
            cin >> u >> v >> w;
            u--;
            v--;
            aristas.pb({u, v, w});
        }
        vi color(q);
        vi primerNodo(n, -1);
        DSUMst mst(q);
        fore(i, q){
            cin >> color[i];
            color[i]--;
            int nodoOriginal = color[i];

            if(primerNodo[nodoOriginal] == -1){
                primerNodo[nodoOriginal] = i;
            }else{
                mst.unir(primerNodo[nodoOriginal], i, 0);
            }
        }
        vector<vii> seg(4 * (m + 1) + 10);
        for(auto arista : aristas){
            int u = arista[0];
            int v = arista[1];
            int w = arista[2];
            if(w > 0){
                meterEnSegmentTree(seg, 1, 0, m, 0, w - 1, {u, v});
            }
            if(w < m){
                meterEnSegmentTree(seg, 1, 0, m, w + 1, m, {u, v});
            }
        }
        DSURollback dsu(n, primerNodo, &mst);
        if(mst.componentes > 1){
            recorrerPesos(seg, 1, 0, m, dsu, mst);
        }
        if(mst.componentes == 1){
            cout << mst.costo << '\n';
        }else{
            cout << -1 << '\n';
        }
    }
    return 0;
}
