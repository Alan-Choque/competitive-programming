/**
 * Author: Alan Choque / lounger
 * Task: $(PROBLEM)
 * Date: $(DATE)
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <climits>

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

int n, m;
vector<string> g;
vi dx = {1, -1, 0, 0};
vi dy = {0, 0, -1, 1};

pair<vector<vector<int>>, pii> bfs(int sx, int sy){
    vector<vector<int>> dist(n, vector<int>(m, -1));
    queue<pii> q;
    q.push({sx, sy});
    dist[sx][sy] = 0;
    while(!q.empty()){
        auto [x, y] = q.front();
        q.pop();
        for(int d = 0; d < 4; d++){
            int nx = x + dx[d];
            int ny = y + dy[d];
            if(nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if(g[nx][ny] == '#') continue;
            if(dist[nx][ny] != -1) continue;
            dist[nx][ny] = dist[x][y] + 1;
            q.push({nx, ny});
        }
    }
    pii maxnode = {sx, sy};
    int maxDist = 0;
    fore(i, n){
        fore(j, m){
            if(dist[i][j] > maxDist){
                maxDist = dist[i][j];
                maxnode = {i, j};
            }
        }
    }
    return {dist, maxnode};
}


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    int caso = 1;
    while(t--){
        cin >> n >> m;
        g.resize(n);
        fore(i, n){
            cin >> g[i];
        }
        pii inicio = {-1, -1};
        fore(i, n){
            fore(j, m){
                if(g[i][j] == '.'){
                    inicio = {i, j};
                        break;
                }
            }
            if(inicio.ff != -1) break;
        }
        auto [disti, u] = bfs(inicio.ff, inicio.ss);
        auto [distu, v] = bfs(u.ff, u.ss);
        auto [distv, c] = bfs(v.ff, v.ss);
        int best = INT_MAX;
        pii res = {-1, -1};
        fore(i, n){
            fore(j, m){
                if(g[i][j] == '#') continue;
                int maxi = max(distu[i][j], distv[i][j]);
                if(maxi < best){
                    best = maxi;
                    res = {i, j};
                }else if(j == res.ss && i < res.ff){
                    res = {i, j};
                }
            }
        }
        cout << "Case " << caso << ": " << res.ff + 1 << " " << res.ss + 1 << '\n';
        caso++;
    }
}
