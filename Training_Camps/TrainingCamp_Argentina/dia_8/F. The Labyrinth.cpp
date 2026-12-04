/**
 * Author: Alan Choque / lounger
 * Task: F. The Labyrinth
 * Date: 7/29/2026 1:26:50 PM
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
vector<string> a;
vvi id;
vi tam;

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

int dfs(int x, int y, int c){
    id[x][y] = c;
    int cnt = 1;
    fore(i, 4){
        int nx = x + dx[i];
        int ny = y + dy[i];
        if(nx < 0 || nx >= n || ny < 0 || ny >= m) continue;
        if(a[nx][ny] == '*' || id[nx][ny] != -1) continue;
        cnt += dfs(nx, ny, c);
    }
    return cnt;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> m;
    a.resize(n);
    id.assign(n, vi(m, -1));
    for(auto &s : a){
        cin >> s;
    }
    fore(i, n){
        fore(j, m){
            if(a[i][j] == '.' && id[i][j] == -1){
                tam.pb(dfs(i, j, SIZE(tam)));
            }
        }
    }
    fore(i, n){
        fore(j, m){
            if(a[i][j] == '.'){
                continue;
            }
            set<int> s;
            int res = 1;
            fore(d, 4){
                int x = i + dx[d];
                int y = j + dy[d];
                if(x >= 0 && x < n && y >= 0 && y < m && a[x][y] == '.'){
                    s.insert(id[x][y]);
                }
            }
            for(int c : s){
                res += tam[c];
            }
            a[i][j] = char('0' + res % 10);
        }
    }
    for(auto &s : a){
        cout << s<< endl;
    }
}
