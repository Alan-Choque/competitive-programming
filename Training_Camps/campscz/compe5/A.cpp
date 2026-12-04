/**
 * Author: Alan Choque / lounger
 * Task: A - Sala de Escape
 * Date: 5/30/2026
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <memory>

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

int r, c;
vector<string> g;
vvi dis;
vi dx = {1, -1, 0, 0};
vi dy = {0, 0, 1, -1};

void bfs(pii sal){
    queue<pii> q;
    q.push(sal);
    dis[sal.ff][sal.ss] = 0;
    while(!q.empty()){
        pii u = q.front();
        q.pop();
        fore(i, 4){
            int xx = u.ff + dx[i];
            int yy = u.ss + dy[i];
            if(xx < 0 || xx >= r || yy < 0 || yy >= c) continue;
            if(g[xx][yy] == '#' || g[xx][yy] == 'X') continue;
            if(dis[xx][yy] != -1) continue;
            dis[xx][yy] = dis[u.ff][u.ss] + 1;
            q.push({xx, yy});
        }
    }
}
int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> r >> c;
    g.resize(r);
    in(g);
    pii sal;
    fore(i, r){
        fore(j, c){
            if(g[i][j] == 'E'){
                sal = {i, j};
            }
        }
    }
    dis.assign(r, vi(c, - 1));
    bfs(sal);
    int Q;
    cin >> Q;
    int mx[4] = {0, 1, 0, -1};
    int my[4] = {-1, 0, 1, 0};
    char move[4] = {'L', 'D', 'R', 'U'};
    while(Q--){
        int x, y;
        cin >> x >> y;
        x--; y--;
        if(g[x][y] == '#'){
            cout << "W\n";
        }else if(g[x][y] == 'X'){
            cout << "X\n";
        }else if(g[x][y] == 'E'){
            cout << "E\n";
        }else if(dis[x][y] == -1){
            cout << "?\n";
        }else{
            char res = '?';
            fore(i, 4){
                int xx = x + mx[i];
                int yy = y + my[i];
                if(xx < 0 || xx >= r || yy < 0 || yy >= c) continue;
                if(dis[xx][yy] == dis[x][y] - 1){
                    res = move[i];
                    break;
                }
            }
            cout << res << '\n';
        }
    }

    return 0;
}
