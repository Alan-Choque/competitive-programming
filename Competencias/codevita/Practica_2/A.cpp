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
    vector<string> a(n, string(m, '.'));
    fore(i, n){
        fore(j, m){
            cin >> a[i][j];
        }
    }
    if(n == 1 || m == 1){
        cout << 0 << '\n';
        return 0;
    }
    int r = -1;
    bool ver = false;
    fore(i, m){
        if(a[0][i] == 'R' && a[n-1][i] == 'R'){
            r = i;
            ver = true;
            break;
        }
    }
    if(r == -1){
        fore(i, n){
            if(a[i][0] == 'R' && a[i][m - 1] == 'R'){
                r = i;
                break;
            }
        }
    }
    if(r == -1){
        cout << 0 << '\n';
        return 0;
    }
    vvi cable(n, vi(m));
    fore(i, n){
        fore(j, m){
            bool rod = ver ? j == r : i == r;
            if(!rod){
                cable[i][j] = (a[i][j] == 'C');
            }else if(ver){
                cable[i][j] = (a[i][j] == 'C' || (j > 0 && j + 1 < m && a[i][j-1] == 'C' && a[i + 1][j] == 'C'));
            }else{
                cable[i][j] = (a[i][j] == 'C' || (i > 0 && i + 1 < n && a[i-1][j] == 'C' && a[i+1][j] == 'C'));
            }
        }
    }
    vi dx = {1, -1, 0, 0}, dy = {0, 0, 1, -1};
    int x = -1, y = -1;
    for(int i = 0; i < n && x == -1; i++){
        fore(j, m){
            if(!cable[i][j]) continue;
            if(i != 0 && i != n - 1 && j != 0 && j != m - 1) continue;
            int grado = 0;
            fore(k, 4){
                int ni = i + dx[k], nj = j + dy[k];
                if(ni >= 0 && ni < n && nj >= 0 && nj < m) grado += cable[ni][nj];
            }
            if(grado == 0){
                x = i;
                y = j;
                break;
            }
        }
    }
    string p;
    int px = -1, py = -1;
    while(x != -1){
        bool cruce = ver ? y == r : x == r;
        if(cruce){
            if(!p.empty() && p.back() == a[x][y]){
                p.pop_back();
            }else{
                p.pb(a[x][y]);
            }
        }
        int nx = -1, ny = -1;
        fore(k, 4){
            int ni = x + dx[k], nj = y + dy[k];
            if(ni < 0 || ni >= n || nj < 0 || nj >= m) continue;
            if(!cable[ni][nj]) continue;
            if(ni == px && nj == py) continue;
            nx = ni;
            ny = nj;
            break;
        }
        px = x;
        py = y;
        x = nx;
        y = ny;
    }
    cout << SIZE(p) / 2 << '\n'; 
}
