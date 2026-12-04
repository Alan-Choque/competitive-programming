#include<bits/stdc++.h>

using namespace std;

struct DSU{
    vector<int> p, tam;
    DSU(int n){
        p.resize(n + 1);
        tam.assign(n + 1, 1);
        iota(p.begin(), p.end(), 0);
    }
    int buscar(int x){
        while(p[x] != x){
            p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }
    void unir(int a, int b){
        a = buscar(a);
        b = buscar(b);
        if(a == b) return;
        if(tam[a] < tam[b]){
            swap(a, b);
        }
        p[b] = a;
        tam[a] += tam[b];
    }
};

struct Arista{
    int u, v, w;
};

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    vector<Arista> ar(M);
    for(int i = 0; i < M; i++){
        cin >> ar[i].u >> ar[i].v >> ar[i].w;
    }
    sort(ar.begin(), ar.end(), [](Arista a, Arista b){
        return a.w < b.w;
    });
    DSU dsu(N);
    long long res = 0;
    for(int i = 0; i < M; ){
        int j = i;
        while(j < M && ar[j].w == ar[i].w){
            j++;
        }
        vector<pair<int,int>> aux;
        vector<int> comp;
        for(int k = i; k < j; k++){
            int a = dsu.buscar(ar[k].u);
            int b = dsu.buscar(ar[k].v);
            if(a == b){
                res++;
            }else{
                aux.push_back({a, b});
                comp.push_back(a);
                comp.push_back(b);
            }
        }
        sort(comp.begin(), comp.end());
        comp.erase(unique(comp.begin(), comp.end()), comp.end());
        int n = comp.size();
        int m = aux.size();
        vector<vector<pair<int,int>>> g(n);
        for(int k = 0; k < m; k++){
            int a = lower_bound(comp.begin(), comp.end(), aux[k].first) - comp.begin();
            int b = lower_bound(comp.begin(), comp.end(), aux[k].second) - comp.begin();
            g[a].push_back({b, k});
            g[b].push_back({a, k});
        }
        vector<int> tin(n, -1), low(n), idx(n, 0), par(n, -1), parAr(n, -1);
        vector<int> puente(m, 0);
        int tiempo = 0;
        for(int s = 0; s < n; s++){
            if(tin[s] != -1) continue;
            tin[s] = low[s] = tiempo++;
            vector<int> p;
            p.push_back(s);
            while(!p.empty()){
                int v = p.back();
                if(idx[v] < (int)g[v].size()){
                    auto [to, id] = g[v][idx[v]++];
                    if(id == parAr[v]){
                        continue;
                    }
                    if(tin[to] == -1){
                        par[to] = v;
                        parAr[to] = id;
                        tin[to] = low[to] = tiempo++;
                        p.push_back(to);
                    }else{
                        low[v] = min(low[v], tin[to]);
                    }
                }else{
                    p.pop_back();
                    if(parAr[v] != -1){
                        int p = par[v];
                        if(low[v] > tin[p]){
                            puente[parAr[v]] = 1;
                        }
                        low[p] = min(low[p], low[v]);
                    }
                }
            }
        }
        for(int k = 0; k < m; k++){
            if(!puente[k]){
                res++;
            }
        }
        for(int k = i; k < j; k++){
            dsu.unir(ar[k].u, ar[k].v);
        }

        i = j;
    }
    cout << res << '\n';
    return 0;
}
