/**
 * Author: Alan Choque / zoryn
 * Task: C. Run, Fix, Repeat
 * Date: 4/11/2026 9:00:20 AM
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

int N;
vector<string> grid;
vii all_empty;
vii posibles;

int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

vvi get_distances(int sr, int sc) {
    vvi dist(N, vi(N, -1));
    queue<pii> q;
    q.push(mp(sr, sc));
    dist[sr][sc] = 0;
    
    while(!q.empty()) {
        pii cur = q.front(); 
        q.pop();
        int r = cur.ff;
        int c = cur.ss;
        
        fore(i, 4) {
            int nr = r + dr[i], nc = c + dc[i];
            if(nr >= 0 && nr < N && nc >= 0 && nc < N && grid[nr][nc] != '#') {
                if(dist[nr][nc] == -1) {
                    dist[nr][nc] = dist[r][c] + 1;
                    q.push(mp(nr, nc));
                }
            }
        }
    }
    return dist;
}

int main() {
    if (!(cin >> N)) return 0;
    grid.resize(N);
    fore(i, N) {
        cin >> grid[i];
        fore(j, N) {
            if(grid[i][j] != '#') { 
                all_empty.pb(mp(i, j));
            }
        }
    }
    
    posibles = all_empty;
    int T = 10000;
    
    mt19937 rng(1337); 
    
    while(T--) {
        if(posibles.empty()) posibles = all_empty; 
        
        int idx = rng() % SIZE(posibles);
        int qr = posibles[idx].ff;
        int qc = posibles[idx].ss;
        
        cout << qr + 1 << " " << qc + 1 << endl; 
        
        int d;
        cin >> d;
        
        if(d == -1) break; 
        
        if(d == 0) {
            posibles = all_empty;
        } else {
            vvi dist = get_distances(qr, qc);
            vii next_posibles;
            
            fore(i, SIZE(posibles)) {
                pii p = posibles[i];
                if(dist[p.ff][p.ss] == d) {
                    next_posibles.pb(p);
                }
            }
            posibles = next_posibles;
        }
    }
    
    return 0;
}
