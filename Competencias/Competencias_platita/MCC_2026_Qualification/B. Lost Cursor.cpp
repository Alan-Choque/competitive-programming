/**
 * Author: Alan Choque / zoryn
 * Task: B. Lost Cursor
 * Date: 4/11/2026 11:04:13 AM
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


/**
 * Author: Alan Choque / zoryn
 * Task: B. Lost Cursor (Turbo Edition)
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
#define pii pair<int, int>
#define vii vector<pii>
#define all(v) v.begin(), v.end()
#define fore(i, n) for(int i = 0; i < n; i++)
#define SIZE(v) (int)v.size()

int N, M;
vector<string> grid;
vector<vi> dist_black;

void precalc_distances() {
    dist_black.assign(N, vi(M, 1e9));
    queue<pii> q;
    fore(i, N) fore(j, M) {
        if(grid[i][j] == '1') { 
            dist_black[i][j] = 0;
            q.push({i, j});
        }
    }
    int dr[] = {-1, 1, 0, 0};
    int dc[] = {0, 0, -1, 1};
    
    while(!q.empty()) {
        auto [r, c] = q.front(); q.pop();
        fore(i, 4) {
            int nr = r + dr[i], nc = c + dc[i];
            if(nr >= 0 && nr < N && nc >= 0 && nc < M) {
                if(dist_black[nr][nc] > dist_black[r][c] + 1) {
                    dist_black[nr][nc] = dist_black[r][c] + 1;
                    q.push({nr, nc});
                }
            }
        }
    }
}

bool has[505][505];

vii simulate(const vii& state, char move) {
    vii new_state;
    for(auto& p : state) has[p.ff][p.ss] = false; 
    
    for(auto& p : state) {
        int r = p.ff, c = p.ss;
        if(move == 'U') r = max(0, r - 1);
        else if(move == 'D') r = min(N - 1, r + 1);
        else if(move == 'L') c = max(0, c - 1);
        else if(move == 'R') c = min(M - 1, c + 1);
        
        if(grid[r][c] == '1') continue; 
        
        if(!has[r][c]) {
            has[r][c] = true;
            new_state.pb({r, c});
        }
    }
    for(auto& p : new_state) has[p.ff][p.ss] = false; 
    return new_state;
}

bool is_different(const vii& a, const vii& b) {
    if(SIZE(a) != SIZE(b)) return true;
    fore(i, SIZE(a)) if(a[i] != b[i]) return true;
    return false;
}

int main() {
    ios_base::sync_with_stdio(false); cin.tie(NULL);
    
    if (!(cin >> N >> M)) {
        cerr << "ERROR FATAL: No pude leer el input. ¿Seguro que el .txt existe y no esta vacio?\n";
        return 0;
    }
    cerr << ">> Mapa cargado con exito: " << N << "x" << M << " pixeles.\n";

    grid.resize(N);
    fore(i, N) cin >> grid[i];
    
    precalc_distances();
    
    vii initial_active;
    fore(i, N) fore(j, M) {
        if(grid[i][j] == '0') initial_active.pb({i, j});
    }
    
    mt19937 rng(1337);
    string best_ans = "";
    fore(i, 5005) best_ans += "U"; 
    
    auto start_time = chrono::high_resolution_clock::now();
    int iter = 0;
    
    while(true) {
        auto current_time = chrono::high_resolution_clock::now();
        if(chrono::duration<double>(current_time - start_time).count() > 5.0) break;
        
        vii active = initial_active;
        string ans = "";
        
        while(!active.empty() && SIZE(ans) < 5000) {
            int best_size = 1e9;
            ll best_dist = 1e18;
            char best_move = ' ';
            vii best_state;
            
            vector<char> dirs = {'U', 'D', 'L', 'R'};
            shuffle(all(dirs), rng); 
            
            for(char d : dirs) {
                vii sim = simulate(active, d);
                if(!is_different(sim, active)) continue; 
                
                ll cur_dist = 0;
                // OPTIMIZACIÓN EXTREMA: Muestreo de distancias para ir 100x más rápido
                int step = max(1, SIZE(sim) / 1000); 
                for(int i = 0; i < SIZE(sim); i += step) {
                    cur_dist += dist_black[sim[i].ff][sim[i].ss];
                }
                
                if(SIZE(sim) < best_size || (SIZE(sim) == best_size && cur_dist < best_dist)) {
                    best_size = SIZE(sim);
                    best_dist = cur_dist;
                    best_move = d;
                    best_state = sim;
                }
            }
            
            if(best_move == ' ') break; 
            ans += best_move;
            active = best_state;
        }
        
        if(active.empty() && SIZE(ans) < SIZE(best_ans)) {
            best_ans = ans;
            cerr << "  NUEVO RECORD! Secuencia reducida a: " << SIZE(best_ans) << " movimientos\n";
        }
        iter++;
    }
    
    if(SIZE(best_ans) > 5000) {
        cerr << "No encontre secuencia valida :(\n";
        cout << "U\n"; // Seguro para que el archivo no quede vacio
    }
    else cout << best_ans << "\n";
    
    return 0;
}
