#include <bits/stdc++.h>

using namespace std;

#define ll long long

struct Evento {
    int pos;  
    int tipo;
    double costo; 
    int indice;

    bool operator<(const Evento& other) const {
        if (pos != other.pos) {
            return pos < other.pos;
        }
        return tipo < other.tipo;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(NULL);

    ll n, m, l;
    double x, y;
    cin >> n >> m >> l >> x >> y;

    vector<Evento> eventos;
    vector<ll> posiciones_p(m);

    for (int i = 0; i < n; ++i) {
        ll s, t;
        cin >> s >> t;
        double costo_i = (double)(t - s) / x + (double)(l - t) / y;
        
        eventos.push_back({(int)s, 1, costo_i, i});
        eventos.push_back({(int)t, 3, costo_i, i});
    }
    
    for (int j = 0; j < m; ++j) {
        ll p;
        cin >> p;
        posiciones_p[j] = p;
        eventos.push_back({(int)p, 2, 0.0, j});
    }

    sort(eventos.begin(), eventos.end());
    
    multiset<double> costos_activos;
    vector<double> respuestas(m);

    for (const auto& e : eventos) {
        if (e.tipo == 1) {
            costos_activos.insert(e.costo);
        } else if (e.tipo == 3) {
            costos_activos.erase(costos_activos.find(e.costo));
        } else {
            int indice_persona = e.indice;
            ll p = posiciones_p[indice_persona];
            
            double tiempo_caminar = (double)(l - p) / y;
            double tiempo_min = tiempo_caminar;
            
            if (!costos_activos.empty()) {
                double tiempo_min_bus = *costos_activos.begin();
                tiempo_min = min(tiempo_caminar, tiempo_min_bus);
            }
            
            respuestas[indice_persona] = tiempo_min;
        }
    }
    
    cout << fixed << setprecision(10);
    for (int j = 0; j < m; ++j) {
        cout << respuestas[j] << "\n";
    }

    return 0;
}