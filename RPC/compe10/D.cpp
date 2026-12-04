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


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    int h, d;
    cin >> h >> d;
    vector<string> g(n);
    fore(i, n){
        cin >> g[i];
    }
    int sx = -1, sy = -1;
    int tx = -1, ty = -1;
    int V = n * m;
    const unsigned short INF = 65535;
    vector<unsigned short> bad(V, INF);
    vector<unsigned short> good(V, INF);
    queue<int> q;
    fore(i, n){
        fore(j, m){
            int id = i * m + j;
            if(g[i][j] == 'S' || g[i][j] == 'B'){
                bad[id] = 0;
                q.push(id);
            }
            if(g[i][j] == 'Y'){
                sx = i;
                sy = j;
            }
            if(g[i][j] == 'A'){
                tx = i;
                ty = j;
            }
        }
    }
    vi dx8 = {-1,-1,-1,0,0,1,1,1};
    vi dy8 = {-1,0,1,-1,1,-1,0,1};
    while(!q.empty()){
        int id = q.front();
        q.pop();
        int x = id / m;
        int y = id % m;
        if(bad[id] == h) continue;
        fore(i, 8){
            int nx = x + dx8[i];
            int ny = y + dy8[i];
            if(nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            int nid = nx * m + ny;
            if(bad[nid] != INF) continue;
            bad[nid] = bad[id] + 1;
            q.push(nid);
        }
    }
    fore(i, n){
        fore(j, m){
            int id = i * m + j;
            if(g[i][j] == 'Y' || g[i][j] == 'A'){
                good[id] = 0;
                q.push(id);
            }else if(g[i][j] == 'R' && bad[id] > h){
                good[id] = 0;
                q.push(id);
            }
        }
    }
    vi dx = {1, -1, 0, 0};
    vi dy = {0, 0, -1, 1};
    while(!q.empty()){
        int id = q.front();
        q.pop();
        int x = id / m;
        int y = id % m;
        if(good[id] == d) continue;
        fore(i, 4){
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            int nid = nx * m + ny;
            if(good[nid] != INF) continue;
            good[nid] = good[id] + 1;
            q.push(nid);
        }
    }
    vi dist(V, -1);
    int s = sx * m + sy;
    int t = tx * m + ty;
    dist[s] = 0;
    q.push(s);
    while(!q.empty()){
        int id = q.front();
        q.pop();
        int x = id / m;
        int y = id % m;
        fore(i, 4){
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            int nid = nx * m + ny;
            if(dist[nid] != -1) continue;
            if(bad[nid] <= h) continue;
            if(good[nid] > d) continue;
            if(g[nx][ny] == 'R') continue;
            dist[nid] = dist[id] + 1;
            q.push(nid);
        }
    }
    if(dist[t] == -1){
        cout << "OSIDEO WILL DIE\n";
    }else{
        cout << dist[t] << '\n';
    }
}
