/**
 * Author: Alan Choque / lounger
 * Task: Labyrinth
 * Date: 5/28/2026 1:38:02 PM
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

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    vector<string> g(n);
    in(g);
    vector<vector<pair<int, int>>> parent(n, vector<pair<int, int>>(m, {-1, -1}));
    vi dx = {-1, 1, 0 , 0};
    vi dy = {0, 0, -1, 1};
    vector<char> mv = {'U', 'D', 'L', 'R'};
    int sx = -1, sy = -1;
    int tx = -1, ty = -1;
    fore(i, n){
        fore(j, m){
            if(g[i][j] == 'A'){
                sx = i; sy = j;
            }
            if(g[i][j] == 'B'){
                tx = i;  ty = j;
            }
        }
    }
    queue<pair<int, int>> q;
    vvi dist(n, vi(m, -1));
    vector<vector<char>> how(n, vector<char>(m));
    dist[sx][sy] = 0;
    parent[sx][sy] = {sx, sy};
    q.push({sx, sy});
    while(!q.empty()){
        auto [x, y] = q.front();
        q.pop();
        fore(i, 4){
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if(g[nx][ny] == '#') continue;
            if(dist[nx][ny] != -1) continue;
            dist[nx][ny] = dist[x][y] + 1;
            parent[nx][ny] = {x, y};
            how[nx][ny] = mv[i];
            q.push({nx, ny});
        }
    }
    if(dist[tx][ty] == -1){
        cout << "NO\n";
        return 0;
    }
    int x = tx;
    int y = ty;
    string path;
    while(x != sx || y != sy){
        path.pb(how[x][y]);
        auto [px, py] = parent[x][y];
        x = px;
        y = py;
    }
    reverse(all(path));
    cout << "YES\n";
    cout << SIZE(path) << endl;
    cout << path << endl;
}
