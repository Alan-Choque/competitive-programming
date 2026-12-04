/**
 * Author: Alan Choque / zoryn
 * Task: A. Beutsche Dahn
 * Date: 4/11/2026 9:00:20 AM
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <cstddef>
#include <string>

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
/*
struct Pasajero {
    int id, ini, dest, tiempo;
    int rides = 0;
    bool recogido = false;
    bool llegado = false;
};
 
struct Tren {
    int id, pos, capacidad;
    vi  pasajeros;
    int targetPick = -1;
    int targetDest = -1;
};
 
int V, E, T, C, N;
vvi adj;
vvi BFS_dist;
vvi BFS_sig;
 
void precomp() {
    BFS_dist.assign(V + 1, vi(V + 1, -1));
    BFS_sig .assign(V + 1, vi(V + 1, -1));
    for (int src = 1; src <= V; src++) {
        queue<int> q;
        BFS_dist[src][src] = 0;
        q.push(src);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (BFS_dist[src][v] == -1) {
                    BFS_dist[src][v] = BFS_dist[src][u] + 1;
                    BFS_sig[src][v]  = (u == src) ? v : BFS_sig[src][u];
                    q.push(v);
                }
            }
        }
    }
}
 
int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> V >> E;
    adj.resize(V + 1);
    fore(i, E) {
        int u, v; cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    cin >> T;
    vector<Tren> trenes(T + 1);
    for (int i = 1; i <= T; i++) {
        trenes[i].id = i;
        cin >> trenes[i].pos;
    }
    cin >> C;
    for (int i = 1; i <= T; i++) trenes[i].capacidad = C;
    cin >> N;
    vector<Pasajero> pass(N + 1);
    for (int i = 1; i <= N; i++) {
        pass[i].id = i;
        cin >> pass[i].ini >> pass[i].dest >> pass[i].tiempo;
    }
 
    precomp();
 
    struct TickOut {
        vector<string> acciones;
        vector<string> movs;
    };
    int llegados = 0;
    int tick = 1;
    vector<TickOut> salida;

    while (llegados < N && tick <= 1000000) {
        TickOut to;
        for (int i = 1; i <= T; i++) {
            Tren &tr = trenes[i];
            for (auto it = tr.pasajeros.begin(); it != tr.pasajeros.end(); ) {
                int pid = *it;
                if (tr.pos == pass[pid].dest) {
                    to.acciones.pb("drop " + to_string(i) + " " + to_string(pid));
                    pass[pid].llegado = true;
                    pass[pid].recogido = false;
                    llegados++;
                    it = tr.pasajeros.erase(it);
                    if (tr.targetPick == pid) tr.targetPick = -1;
                } else {
                    ++it;
                }
            }
            if (!tr.pasajeros.empty()) {
                int best = -1, bd = INT_MAX;
                for (int pid : tr.pasajeros) {
                    int d = BFS_dist[tr.pos][pass[pid].dest];
                    if (d < bd) { bd = d; best = pass[pid].dest; }
                }
                tr.targetDest = best;
                tr.targetPick = -1;
            }
        }

        for (int i = 1; i <= T; i++) {
            Tren &tr = trenes[i];
            if (SIZE(tr.pasajeros) >= tr.capacidad) continue;
            for (int p = 1; p <= N; p++) {
                if (SIZE(tr.pasajeros) >= tr.capacidad) break;
                Pasajero &pa = pass[p];
                if (pa.llegado || pa.recogido) continue;
                if (pa.tiempo > tick) continue;
                if (pa.ini != tr.pos) continue;
                if (pa.rides >= 4) continue;
                to.acciones.pb("pick " + to_string(i) + " " + to_string(p));
                tr.pasajeros.pb(p);
                pa.recogido = true;
                pa.rides++;
                tr.targetPick = -1;
                int best = -1, bd = INT_MAX;
                for (int pid : tr.pasajeros) {
                    int d = BFS_dist[tr.pos][pass[pid].dest];
                    if (d < bd) { bd = d; best = pass[pid].dest; }
                }
                tr.targetDest = best;
            }
        }

        vi idleTrenes;
        for (int i = 1; i <= T; i++)
            if (trenes[i].pasajeros.empty())
                idleTrenes.pb(i);

        vi candidates;
        for (int p = 1; p <= N; p++)
            if (!pass[p].llegado && !pass[p].recogido && pass[p].tiempo <= tick)
                candidates.pb(p);

        if (candidates.empty())
            for (int p = 1; p <= N; p++)
                if (!pass[p].llegado && !pass[p].recogido)
                    candidates.pb(p);

        vector<tuple<int,int,int>> pairs;
        pairs.reserve(SIZE(idleTrenes) * SIZE(candidates));
        for (int ti : idleTrenes)
            for (int p : candidates) {
                int cost = BFS_dist[trenes[ti].pos][pass[p].ini] + BFS_dist[pass[p].ini][pass[p].dest];
                pairs.pb({cost, ti, p});
            }
        sort(all(pairs));

        vector<bool> trainUsed(T + 1, false);
        vector<bool> passUsed (N + 1, false);

        for (auto &[cost, ti, p] : pairs) {
            if (trainUsed[ti] || passUsed[p]) continue;
            if (pass[p].llegado || pass[p].recogido) continue;
            trainUsed[ti] = true;
            passUsed[p] = true;
            trenes[ti].targetPick = p;
            trenes[ti].targetDest = pass[p].ini;
        }

        for (int i : idleTrenes)
            if (!trainUsed[i])
                trenes[i].targetDest = -1;

        set<pii> usedEdges;
        vi orden;
        for (int i = 1; i <= T; i++) orden.pb(i);
        sort(all(orden), [&](int a, int b) {
            int pa_ = SIZE(trenes[a].pasajeros);
            int pb_ = SIZE(trenes[b].pasajeros);
            if (pa_ != pb_) return pa_ > pb_;
            int da = (trenes[a].targetDest != -1) ? BFS_dist[trenes[a].pos][trenes[a].targetDest] : INT_MAX;
            int db = (trenes[b].targetDest != -1) ? BFS_dist[trenes[b].pos][trenes[b].targetDest] : INT_MAX;
            return da < db;
        });

        for (int i : orden) {
            Tren &tr = trenes[i];
            if (tr.targetDest == -1 || tr.targetDest == tr.pos) continue;
            int nextCity = BFS_sig[tr.pos][tr.targetDest];
            if (nextCity == -1) continue;
            pii edge = {min(tr.pos, nextCity), max(tr.pos, nextCity)};
            if (!usedEdges.count(edge)) {
                usedEdges.insert(edge);
                to.movs.pb(to_string(i) + " " + to_string(nextCity));
                tr.pos = nextCity;
            } else {
                int directDist = BFS_dist[tr.pos][tr.targetDest];
                int bestAlt = -1, bestCost = INT_MAX;
                for (int alt : adj[tr.pos]) {
                    pii altEdge = {min(tr.pos, alt), max(tr.pos, alt)};
                    if (usedEdges.count(altEdge)) continue;
                    int desvio = 1 + BFS_dist[alt][tr.targetDest];
                    if (desvio <= directDist + 2 && desvio < bestCost) {
                        bestCost = desvio;
                        bestAlt  = alt;
                    }
                }
                if (bestAlt != -1) {
                    pii altEdge = {min(tr.pos, bestAlt), max(tr.pos, bestAlt)};
                    usedEdges.insert(altEdge);
                    to.movs.pb(to_string(i) + " " + to_string(bestAlt));
                    tr.pos = bestAlt;
                }
            }
        }
        salida.pb(to);
        tick++;
    }

    int S = tick - 1;
    cout << S << "\n";
    for (int t = 1; t <= S; t++) {
        TickOut &to = salida[t - 1];
        cout << SIZE(to.acciones) << "\n";
        for (auto &a : to.acciones) cout << a << "\n";
        cout << SIZE(to.movs) << "\n";
        for (auto &m : to.movs) cout << m << "\n";
    }
    return 0;
}
*/
/**
 * Author: Alan Choque / zoryn
 * Task: A. Beutsche Dahn (Optimizer Version)
 * Date: 4/11/2026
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
#define all(v) v.begin(), v.end()
#define SIZE(v) (int)v.size()

struct Pasajero {
    int id, ini, dest, tiempo;
    int rides = 0;
    bool recogido = false;
    bool llegado = false;
    int tiempo_llegada = 0;
};
 
struct Tren {
    int id, pos, capacidad;
    vi  pasajeros;
    int targetPick = -1;
    int targetDest = -1;
};
 
int V, E, T, C, N;
vvi adj;
vvi BFS_dist;
vvi BFS_sig;
 
void precomp() {
    BFS_dist.assign(V + 1, vi(V + 1, -1));
    BFS_sig .assign(V + 1, vi(V + 1, -1));
    for (int src = 1; src <= V; src++) {
        queue<int> q;
        BFS_dist[src][src] = 0;
        q.push(src);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (int v : adj[u]) {
                if (BFS_dist[src][v] == -1) {
                    BFS_dist[src][v] = BFS_dist[src][u] + 1;
                    BFS_sig[src][v]  = (u == src) ? v : BFS_sig[src][u];
                    q.push(v);
                }
            }
        }
    }
}

// Calcula la penalización según las reglas de Codeforces
double get_penalty(int rides) {
    if (rides == 1) return 1.0;
    if (rides == 2) return 1.05;
    if (rides == 3) return 1.2;
    if (rides == 4) return 1.5;
    return 1000000.0; // Penalización masiva si excede 4
}
 
int main(int argc, char* argv[]) {
    // Para poder pasar un límite de tiempo por la terminal (ej: ./A.exe 60)
    int TIME_LIMIT_SECONDS = 10; 
    if (argc > 1) TIME_LIMIT_SECONDS = atoi(argv[1]);

    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> V >> E;
    adj.resize(V + 1);
    for(int i=0; i<E; ++i) {
        int u, v; cin >> u >> v;
        adj[u].pb(v);
        adj[v].pb(u);
    }
    cin >> T;
    vector<Tren> trenes_base(T + 1);
    for (int i = 1; i <= T; i++) {
        trenes_base[i].id = i;
        cin >> trenes_base[i].pos;
    }
    cin >> C;
    for (int i = 1; i <= T; i++) trenes_base[i].capacidad = C;
    cin >> N;
    vector<Pasajero> pass_base(N + 1);
    for (int i = 1; i <= N; i++) {
        pass_base[i].id = i;
        cin >> pass_base[i].ini >> pass_base[i].dest >> pass_base[i].tiempo;
    }
 
    precomp();
 
    struct TickOut {
        vector<string> acciones;
        vector<string> movs;
    };

    double best_score = 1e18; // Inicialmente un score altísimo
    vector<TickOut> best_salida;
    int best_S = 0;
    int iteraciones = 0;

    // Configuración de aleatoriedad
    mt19937 rng(1337); 
    auto start_time = chrono::high_resolution_clock::now();

    while (true) {
        // Chequeo de tiempo
        auto current_time = chrono::high_resolution_clock::now();
        double elapsed = chrono::duration<double>(current_time - start_time).count();
        if (elapsed > TIME_LIMIT_SECONDS) break;

        // Reiniciar estado para una nueva simulación
        vector<Tren> trenes = trenes_base;
        vector<Pasajero> pass = pass_base;
        vector<TickOut> salida;
        int llegados = 0;
        int tick = 1;
        bool failed = false;

        // Factor de aleatoriedad (va bajando ligeramente o se mantiene constante)
        int max_ruido = 3; 

        while (llegados < N && tick <= 1000000) {
            TickOut to;
            for (int i = 1; i <= T; i++) {
                Tren &tr = trenes[i];
                for (auto it = tr.pasajeros.begin(); it != tr.pasajeros.end(); ) {
                    int pid = *it;
                    if (tr.pos == pass[pid].dest) {
                        to.acciones.pb("drop " + to_string(i) + " " + to_string(pid));
                        pass[pid].llegado = true;
                        pass[pid].recogido = false;
                        pass[pid].tiempo_llegada = tick;
                        llegados++;
                        it = tr.pasajeros.erase(it);
                        if (tr.targetPick == pid) tr.targetPick = -1;
                    } else {
                        ++it;
                    }
                }
                if (!tr.pasajeros.empty()) {
                    int best = -1, bd = INT_MAX;
                    for (int pid : tr.pasajeros) {
                        int d = BFS_dist[tr.pos][pass[pid].dest];
                        if (d < bd) { bd = d; best = pass[pid].dest; }
                    }
                    tr.targetDest = best;
                    tr.targetPick = -1;
                }
            }

            for (int i = 1; i <= T; i++) {
                Tren &tr = trenes[i];
                if (SIZE(tr.pasajeros) >= tr.capacidad) continue;
                for (int p = 1; p <= N; p++) {
                    if (SIZE(tr.pasajeros) >= tr.capacidad) break;
                    Pasajero &pa = pass[p];
                    if (pa.llegado || pa.recogido || pa.tiempo > tick || pa.ini != tr.pos || pa.rides >= 4) continue;
                    
                    to.acciones.pb("pick " + to_string(i) + " " + to_string(p));
                    tr.pasajeros.pb(p);
                    pa.recogido = true;
                    pa.rides++;
                    tr.targetPick = -1;
                    
                    int best = -1, bd = INT_MAX;
                    for (int pid : tr.pasajeros) {
                        int d = BFS_dist[tr.pos][pass[pid].dest];
                        if (d < bd) { bd = d; best = pass[pid].dest; }
                    }
                    tr.targetDest = best;
                }
            }

            vi idleTrenes;
            for (int i = 1; i <= T; i++) if (trenes[i].pasajeros.empty()) idleTrenes.pb(i);

            vi candidates;
            for (int p = 1; p <= N; p++) if (!pass[p].llegado && !pass[p].recogido && pass[p].tiempo <= tick) candidates.pb(p);
            if (candidates.empty()) for (int p = 1; p <= N; p++) if (!pass[p].llegado && !pass[p].recogido) candidates.pb(p);

            vector<tuple<int,int,int>> pairs;
            pairs.reserve(SIZE(idleTrenes) * SIZE(candidates));
            for (int ti : idleTrenes) {
                for (int p : candidates) {
                    int dist_real = BFS_dist[trenes[ti].pos][pass[p].ini] + BFS_dist[pass[p].ini][pass[p].dest];
                    // MAGIA: Inyección de ruido aleatorio para explorar soluciones alternativas
                    int ruido = rng() % (max_ruido + 1); 
                    pairs.pb({dist_real + ruido, ti, p});
                }
            }
            sort(all(pairs));

            vector<bool> trainUsed(T + 1, false);
            vector<bool> passUsed (N + 1, false);

            for (auto &[cost, ti, p] : pairs) {
                if (trainUsed[ti] || passUsed[p] || pass[p].llegado || pass[p].recogido) continue;
                trainUsed[ti] = true; passUsed[p] = true;
                trenes[ti].targetPick = p;
                trenes[ti].targetDest = pass[p].ini;
            }

            for (int i : idleTrenes) if (!trainUsed[i]) trenes[i].targetDest = -1;

            set<pii> usedEdges;
            vi orden;
            for (int i = 1; i <= T; i++) orden.pb(i);
            
            // Empate aleatorio en el orden de movimiento
            sort(all(orden), [&](int a, int b) {
                int pa_ = SIZE(trenes[a].pasajeros);
                int pb_ = SIZE(trenes[b].pasajeros);
                if (pa_ != pb_) return pa_ > pb_;
                int da = (trenes[a].targetDest != -1) ? BFS_dist[trenes[a].pos][trenes[a].targetDest] : INT_MAX;
                int db = (trenes[b].targetDest != -1) ? BFS_dist[trenes[b].pos][trenes[b].targetDest] : INT_MAX;
                if (da != db) return da < db;
                return (rng() % 2 == 0); // Aleatoriedad en empates
            });

            for (int i : orden) {
                Tren &tr = trenes[i];
                if (tr.targetDest == -1 || tr.targetDest == tr.pos) continue;
                int nextCity = BFS_sig[tr.pos][tr.targetDest];
                if (nextCity == -1) continue;
                
                pii edge = {min(tr.pos, nextCity), max(tr.pos, nextCity)};
                if (!usedEdges.count(edge)) {
                    usedEdges.insert(edge);
                    to.movs.pb(to_string(i) + " " + to_string(nextCity));
                    tr.pos = nextCity;
                } else {
                    int directDist = BFS_dist[tr.pos][tr.targetDest];
                    int bestAlt = -1, bestCost = INT_MAX;
                    for (int alt : adj[tr.pos]) {
                        pii altEdge = {min(tr.pos, alt), max(tr.pos, alt)};
                        if (usedEdges.count(altEdge)) continue;
                        int desvio = 1 + BFS_dist[alt][tr.targetDest];
                        if (desvio <= directDist + 2 && desvio < bestCost) {
                            bestCost = desvio; bestAlt = alt;
                        }
                    }
                    if (bestAlt != -1) {
                        pii altEdge = {min(tr.pos, bestAlt), max(tr.pos, bestAlt)};
                        usedEdges.insert(altEdge);
                        to.movs.pb(to_string(i) + " " + to_string(bestAlt));
                        tr.pos = bestAlt;
                    }
                }
            }
            salida.pb(to);
            tick++;
        }

        if (tick > 1000000) failed = true;

        if (!failed) {
            // Calcular Score Local
            double current_score_sq = 0;
            for (int i = 1; i <= N; ++i) {
                current_score_sq += (pass[i].tiempo_llegada - pass[i].tiempo) * get_penalty(pass[i].rides);
            }
            double current_score = sqrt(current_score_sq);

            // Guardar si es el mejor hasta ahora
            if (current_score < best_score) {
                best_score = current_score;
                best_salida = salida;
                best_S = tick - 1;
                cerr << "NUEVO RECORD Iteracion " << iteraciones << " -> Score: " << best_score << "\n";
            }
        }
        iteraciones++;
    }

    // Al finalizar el tiempo, imprimir el MEJOR resultado encontrado
    if (best_S > 0) {
        cerr << "--- FINAL: Mejor Score = " << best_score << " en " << iteraciones << " iteraciones ---\n";
        cout << best_S << "\n";
        for (int t = 1; t <= best_S; t++) {
            TickOut &to = best_salida[t - 1];
            cout << SIZE(to.acciones) << "\n";
            for (auto &a : to.acciones) cout << a << "\n";
            cout << SIZE(to.movs) << "\n";
            for (auto &m : to.movs) cout << m << "\n";
        }
    } else {
        cerr << "Error: No se encontro solucion valida en el tiempo dado.\n";
    }

    return 0;
}
