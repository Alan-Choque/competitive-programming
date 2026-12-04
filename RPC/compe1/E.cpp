#include<bits/stdc++.h>
using namespace std;

struct carretera{
    int u, v, precio;
};

int main(){
    ios::sync_with_stdio(0); 
    cin.tie(0);
    int n, m, r;
    cin >> n >> m >> r;
    vector<int> equipo(n + 1);
    for(int i = 1; i <= n; i++) equipo[i] = i;
    auto buscar = [&](auto self, int i) -> int {
        if (equipo[i] == i) return i;
        return equipo[i] = self(self, equipo[i]);
    };
    for(int i = 0; i < m; i++){
        int u, v;
        cin >> u >> v;
        int ra = buscar(buscar, u);
        int rb = buscar(buscar, v);
        if(ra != rb) equipo[ra] = rb;
    }
    vector<carretera> ventas(r);
    for(int i = 0; i < r; i++){
        cin >> ventas[i].u >> ventas[i].v >> ventas[i].precio;
    }
    sort(ventas.begin(), ventas.end(), [](const carretera &a, const carretera &b){
        return a.precio < b.precio;
    });
    long long gasto = 0;
    for(int i = 0; i < r; i++){
        int ra = buscar(buscar, ventas[i].u);
        int rb = buscar(buscar, ventas[i].v);
        if(ra != rb){
            gasto += ventas[i].precio;
            equipo[ra] = rb;
        }
    }
    cout << gasto << endl;
    return 0;
}
