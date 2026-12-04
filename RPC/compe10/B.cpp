/**
 * Author: Alan Choque / lounger
 * Task: $(PROBLEM)
 * Date: $(DATE)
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
int N, M;
vector<int> dx = {1, -1, 0, 0}, dy = {0 , 0, 1, -1};
vector<vector<bool>> visi;
vector<string> g;
int dfs(int x, int y){
    visi[x][y] = 1;
    int sz = 1;
    for(int d = 0; d < 4; d++){
        int nx = x + dx[d];
        int ny = y + dy[d];
        if(nx < 0 || nx >= N || ny < 0 || ny >= M){
            continue;
        }
        if(g[nx][ny] != '.') continue;
        if(visi[nx][ny]) continue;
        sz += dfs(nx, ny);
    }
    return sz;
}


int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    while(cin >> N >> M){
        if(N == 0 && M == 0) break;
        g.resize(N);
        visi.assign(N, vector<bool>(M, false));
        int sx = 0, sy = 0;
        fore(i, N){
            cin >> g[i];
            fore(j, M){
                if(g[i][j] == '*'){
                    sx = i; sy = j;
                }
            }
        }
        cout << dfs(sx, sy) << endl;
    }
}
