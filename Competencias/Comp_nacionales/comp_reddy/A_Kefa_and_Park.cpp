
#include <bits/stdc++.h>
using namespace std;
vector<vector<int>> adj;
vector<int> has_cat; // 1 si tiene gato, 0 si no
int max_consecutive_cats;
int valid_restaurants_count = 0;
void dfs(int u, int parent, int current_consecutive_cats) {
    // Si el número de gatos consecutivos actual es mayor que el límite, esta ruta es inválida
    if (current_consecutive_cats > max_consecutive_cats) {
        return;
    }
    // Checar si es un nodo hoja
    if (adj[u].size() == 1 && u != 0) {
        // u != 0 para que no se agregue el nodo 0 (raiz) a la lista de restaurantes válidos
        valid_restaurants_count++;
        return;
    }
    // Caso especial para la raiz si también es hoja (n=1)
    if (adj[u].empty() && u == 0) {
        //para un unico nodo, solo se agrega al count
        valid_restaurants_count++;
        return;
    }
    for (int v : adj[u]) {
        if (v == parent) {
            continue;
        }
        int next_consecutive_cats = has_cat[v] ? (current_consecutive_cats + 1) : 0;
        dfs(v, u, next_consecutive_cats);
    }
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n >> max_consecutive_cats;
    has_cat.resize(n);
    for (int i = 0; i < n; ++i) {
        cin >> has_cat[i];
    }
    adj.resize(n);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        // Ajustar los indices de las listas de adj
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    // Inicial DFS desde laraiz (vertice 0 en 0-indexed)
    // Padre es -1 (o cualquier indice inválido)
    // Inicialmente, el count de gatos consecutivos es el de si el root tiene gato
    dfs(0, -1, has_cat[0]);
    cout << valid_restaurants_count << endl;
    return 0;
}