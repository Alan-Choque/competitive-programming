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

int n, m;
vector<string> g;

vi dx = {1, -1, 0, 0};
vi dy = {0, 0, -1, 1};

bool ok(vi cur, int dir, vi &sig){
    int r1 = cur[0], c1 = cur[1];
    int r2 = cur[2], c2 = cur[3];
    int nr1 = r1 + dx[dir];
    int nc1 = c1 + dy[dir];
    int nr2 = r2 + dx[dir];
    int nc2 = c2 + dy[dir];
    pii npos1, npos2;
    if(nr1 < 0 || nr1 >= n || nc1 < 0 || nc1 >= m) return false;
    if(g[nr1][nc1] == 'O') return false;
    if(g[nr1][nc1] == '#') npos1 = {r1, c1};
    else npos1 = {nr1, nc1};
    if(nr2 < 0 || nr2 >= n || nc2 < 0 || nc2 >= m) return false;
    if(g[nr2][nc2] == 'O') return false;
    if(g[nr2][nc2] == '#') npos2 = {r2, c2};
    else npos2 = {nr2, nc2};
    if(npos1 == npos2){
        npos1 = {r1, c1};
        npos2 = {r2, c2};
    }
    sig = {npos1.ff, npos1.ss, npos2.ff, npos2.ss};
    return true;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> m;
    g.resize(n);
    fore(i, n){
        cin >> g[i];
    }
    int r1, c1, r2, c2;
    cin >> r1 >> c1;
    cin >> r2 >> c2;
    r1--; c1--;
    r2--; c2--;
    vector<vector<vector<vi>>> dist(n, vector<vector<vi>>(m, vvi(n, vi(m, -1))));
    queue<vi> q;
    dist[r1][c1][r2][c2] = 0;
    q.push({r1, c1, r2, c2});
    while(!q.empty()){
        vi cur = q.front();
        q.pop();
        r1 = cur[0]; c1 = cur[1];
        r2 = cur[2]; c2 = cur[3];
        if(g[r1][c1] == 'G' && g[r2][c2] == 'G'){
            cout << dist[r1][c1][r2][c2] << '\n';
            return 0;
        }
        fore(i, 4){
            vi temp = cur;
            while(true){
                vi sig;
                if(!ok(temp, i, sig)) break;
                if(sig == temp) break;
                int nr1 = sig[0], nc1 = sig[1];
                int nr2 = sig[2], nc2 = sig[3];
                if(dist[nr1][nc1][nr2][nc2] == -1){
                    dist[nr1][nc1][nr2][nc2] = dist[r1][c1][r2][c2] + 1;
                    q.push(sig);
                }
                temp = sig;
            }
        }
    }
    cout << -1 << endl;
}
