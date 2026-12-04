/**
 * Author: Alan Choque / lounger
 * Task: Monsters
 * Date: 8/11/2026 7:32:17 PM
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
    fore(i, n){
        cin >> g[i];
    }
    int sx = -1, sy = -1;
    queue<pii> monsters;
    vvi distancemonsters(n, vi(m, 1e9));
    fore(i, n){
        fore(j, m){
            if(g[i][j] == 'A'){
                sx = i; sy = j;
            }else if(g[i][j] == 'M'){
                monsters.push({i, j});
                distancemonsters[i][j] = 0;
            }
        }
    }
    int dx[4] = {-1, 1, 0, 0};
    int dy[4] = {0, 0, -1, 1};
    vvi dist(n, vi(m, -1));
    vector<vii> parent(n, vii(m, {-1, -1}));
    vvi how(n, vi(m, -1));
    string movimientos = "UDLR";
    while(!monsters.empty()){
        auto [x, y] = monsters.front();
        monsters.pop();
        fore(i, 4){
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if(g[nx][ny] == '#') continue;
            if(distancemonsters[nx][ny] != 1e9) continue;
            distancemonsters[nx][ny] = distancemonsters[x][y] + 1;
            monsters.push({nx, ny});
        }
    }
    queue<pair<int, int>> q;
    dist[sx][sy] = 0;
    q.push({sx, sy});
    int tx = -1, ty = -1;
    bool flag = false;
    if(sx == 0 || sx == n - 1 || sy == 0 || sy == m - 1){
        tx = sx; ty = sy;
        flag = true;
    }
    while(!q.empty() && !flag){
        auto [x, y] = q.front();
        q.pop();
        fore(i, 4){
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if(g[nx][ny] == '#') continue;
            if(dist[nx][ny] != -1) continue;
            int nuevadistancia = dist[x][y] + 1;
            if(nuevadistancia >= distancemonsters[nx][ny]) continue;
            dist[nx][ny] = nuevadistancia;
            parent[nx][ny] = {x, y};
            how[nx][ny] = movimientos[i];
            if(nx == 0 || nx == n - 1 || ny == 0 || ny == m - 1){
                tx = nx; ty = ny;
                flag = true;
                break;
            }
            q.push({nx, ny});
        }
    }
    if(!flag){
        cout << "NO\n";
    }else{
        cout << "YES\n";
        string path = "";
        int x = tx, y = ty;
        while(x != sx || y != sy){
            path.pb(how[x][y]);
            auto [px, py] = parent[x][y];
            x = px;
            y = py;
        }
        reverse(all(path));
        cout << SIZE(path) << endl;
        cout << path << endl;
    }
}
