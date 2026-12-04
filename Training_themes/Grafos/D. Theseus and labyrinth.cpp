/**
 * Author: Alan Choque / lounger
 * Task: D. Theseus and labyrinth
 * Date: 9/16/2026 5:08:07 PM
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


// 1 1 1 1
// izq abajo derecha arriba
int mask(char c){
    if(c == '+') return 15;
    if(c == '-') return (1 << 1) | (1 << 3);
    if(c == '|') return (1 << 0) | (1 << 2);
    if(c == '^') return (1 << 0);
    if(c == '>') return (1 << 1);
    if(c == 'v') return (1 << 2);
    if(c == '<') return (1 << 3);
    if(c == 'L') return (1 << 0) | (1 << 1) | (1 << 2);
    if(c == 'R') return (1 << 0) | (1 << 2) | (1 << 3);
    if(c == 'D') return (1 << 0) | (1 << 1) | (1 << 3);
    if(c == 'U') return (1 << 1) | (1 << 2) | (1 << 3);
    return 0;
}

bool ok(char c, int rot, int d){
    int original = (d - rot + 4) % 4;
    return mask(c) & (1 << original);
}


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    vector<string> g(n);
    fore(i, n){
        cin >> g[i];
    }
    int sx, sy, tx, ty;
    cin >> sx >> sy;
    cin >> tx >> ty;
    sx--; sy--; tx--; ty--;
    vector<vector<array<int, 4>>> dist(n, vector<array<int, 4>>(m));
    fore(i, n){
        fore(j, m){
            dist[i][j].fill(-1);
        }
    }
    vi dx = {-1, 0, 1, 0}, dy = {0, 1, 0, -1};
    queue<tuple<int, int, int>> q;
    dist[sx][sy][0] = 0;
    q.push({sx, sy, 0});
    while(!q.empty()){
        auto [x, y, rot] = q.front();
        q.pop();
        int nr = (rot + 1) % 4;
        if(dist[x][y][nr] == -1){
            dist[x][y][nr] = dist[x][y][rot] + 1;
            q.push({x, y, nr});
        }
        fore(i, 4){
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if(!ok(g[x][y], rot, i)) continue;
            int contrario = (i + 2) % 4;
            if(!ok(g[nx][ny], rot, contrario)) continue;
            if(dist[nx][ny][rot] == -1){
                dist[nx][ny][rot] = dist[x][y][rot] + 1;
                q.push({nx, ny, rot});
            }

        }
    }
    int res = INT_MAX;
    fore(rot, 4){
        if(dist[tx][ty][rot] != -1){
            res = min(res, dist[tx][ty][rot]);
        }
    }
    if(res == INT_MAX){
        cout << -1 << endl;
    }else{
        cout << res << endl;
    }
}
