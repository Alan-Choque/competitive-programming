/**
 * Author: Alan Choque / lounger
 * Task: L. Plus from Picture
 * Date: 9/3/2026 12:37:33 PM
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


int dr[] = {-1, 1, 0, 0};
int dc[] = {0, 0, -1, 1};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n, m;
    cin >> n >> m;
    vector<vector<int>> a(n, vector<int>(m));
    fore(i, n){
        fore(j, m){
            char c;
            cin >> c;
            if(c == '.') a[i][j] = 0;
            else a[i][j] = 1;
        }
    }
    int centro = 0;
    int puntas = 0;
    fore(i, n){
        fore(j, m){
            if(a[i][j] == 1){
                int va = 0;
                fore(d, 4){
                    int ni = i + dr[d];
                    int nj = j + dc[d];
                    if(ni >= 0 && ni < n && nj >= 0 && nj < m){
                        if(a[ni][nj] == 1) va++;
                    }
                }
                if(va == 0 || va == 3){
                    cout << "NO\n";
                    return 0;
                }
                if(v == 1) puntas++;
                if(va == 2){
                    bool lc = (i > 0 && i < n - 1 && a[i-1][j] == 1 && a[i+1][j] == 1) || (j > 0 && j < m - 1 && a[i][j-1] == 1 && a[i][j+1] == 1);
                    if(!lc){
                        cout << "NO\n";
                        return 0;
                    }
                }
                if(va == 4){
                    centro++;
                }
            }
        }
    }
    if(centro == 1 && puntas == 4) cout << "YES\n";
    else cout << "NO\n";
    return 0;
}
