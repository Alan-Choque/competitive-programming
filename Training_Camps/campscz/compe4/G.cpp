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

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    vector<string> g(n);
    in(g);
    pii ini, fin;
    fore(i, n){
        fore(j, m){
            if(g[i][j] == 'A') ini = {i, j};
            if(g[i][j] == 'B') fin = {i, j};
        }
    }
    vvi visi(n, vi(m, 0));
    vector<vector<char>> pa(n, vector<char>(m, '?'));
    int dx[4] = {1, -1, 0, 0};
    int dy[4] = {0, 0, 1, -1};
    char movis[4] = {'D', 'U', 'R', 'L'};
    queue<pii> q;
    q.push(ini);
    visi[ini.ff][ini.ss] = 1;
    while(!q.empty()){
        auto [x, y] = q.front();
        q.pop();
        fore(k, 4){
            int nx = x + dx[k];
            int ny = y + dy[k];
            if(nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
            if(g[nx][ny] == '#') continue;
            if(visi[nx][ny]) continue;
            visi[nx][ny] = 1;
            pa[nx][ny] = movis[k];
            q.push({nx, ny});
        }
    }
    if(!visi[fin.ff][fin.ss]){
        cout << "NO\n";
        return 0;
    }
    string res;
    int x = fin.ff;
    int y = fin.ss;
    while(make_pair(x, y) != ini){
        char c = pa[x][y];
        res.pb(c);
        if(c == 'D') x--;
        else if(c == 'U') x++;
        else if(c == 'R') y--;
        else y++;
    }
    reverse(all(res));
    cout << "YES\n";
    cout << SIZE(res) << '\n';
    cout << res << '\n';
    return 0;
}

