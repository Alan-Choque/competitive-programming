/**
 * Author: Alan Choque / lounger
 * Task: $(PROBLEM)
 * Date: $(DATE)
 * "Code beyond limits, Road to World Finals."
 */
#include<bits/stdc++.h>
#include <cmath>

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

struct Estado{
    int x, y, dir;
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    vector<string> a(n);
    fore(i, n){
        while(SIZE(a[i]) < m){
            string s;
            cin >> s;
            a[i] += s;

        }
    }
    vii s, t;
    fore(i, n){
        fore(j, m){
            if(a[i][j] == 'l') s.pb({i, j});
            if(a[i][j] == 'L') t.pb({i, j});
        }
    }
    if(SIZE(s) == 0 || SIZE(t) != SIZE(s)){
        cout << "Impossible\n";
        return 0;
    }
    int d1 = (s[0].ff == s.back().ff ? 0 : 1);
    int d2 = (t[0].ff == t.back().ff ? 0 : 1);
    int fx = t[0].ff, fy = t[0].ss;
    vector<vector<array<int, 2>>> dist(n, vector<array<int, 2>>(m, {-1, -1}));
    queue<Estado> q;
    int x0 = s[0].ff, y0 = s[0].ss;
    q.push({x0, y0, d1});
    dist[x0][y0][d1] = 0;
    vi dx = {-1, 1, 0, 0}, dy = {0, 0, -1, 1};
    while(!q.empty()){
        auto [x,y,dir] = q.front();
        q.pop();
        int pasos = dist[x][y][dir];
        if(x == fx && y == fy && dir == d2){
            cout << pasos << '\n';
            return 0;
        }
        fore(i, 4){
            int nx = x + dx[i];
            int ny = y + dy[i];
            bool ok = 1;
            fore(j, SIZE(s)){
                int xx = nx + (dir == 1 ? j : 0);
                int yy = ny + (dir == 0 ? j : 0);
                if(xx < 0 || xx >= n || yy < 0 || y >= m){
                    ok = 0;
                    break;
                }
                if(a[xx][yy] == 'B') ok = 0;
            }
            if(ok && dist[nx][ny][dir] == -1){
                dist[nx][ny][dir] = pasos + 1;
                q.push({nx, ny, dir});
            }
        }
        if(dir == 0){
            for(int r = x - SIZE(s) + 1; r  <= x; r++){
                if(r < 0 || r + SIZE(s) > n) continue;
                bool ok = true;
                for(int i = r; i < r + SIZE(s); i++){
                    for(int j = y; j < y + SIZE(s); j++){
                        if(a[i][j]=='B') ok = 0;
                    }
                }
                if(!ok) continue;
                for(int j = y; j < y + SIZE(s); j++){
                    if(dist[r][j][1] == -1){
                        dist[r][j][1] = pasos + 1;
                        q.push({r, j, 1});
                    }
                }
            }
        }else{
            for(int c = y - SIZE(s) + 1; c <= y; c++){
                if(c < 0 || c + SIZE(s) > m) continue;
                bool ok = 1;
                for(int i = x; i < x + SIZE(s); i++){
                    for(int j = c;  j < c + SIZE(s); j++){
                        if(a[i][j] == 'B') ok = 0;
                    }
                }
                if(!ok) continue;
                for(int i = x; i < x + SIZE(s); i++){
                    if(dist[i][c][0] == -1){
                        dist[i][c][0] = pasos + 1;
                        q.push({i, c, 0});
                    }
                }
            }
        }
    }
    cout << "Impossible\n";
    return 0;
}
