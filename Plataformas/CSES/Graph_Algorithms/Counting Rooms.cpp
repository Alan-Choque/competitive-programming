/**
 * Author: Alan Choque / lounger
 * Task: Counting Rooms
 * Date: 5/28/2026 1:08:05 PM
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

int N, M, res;
vector<vector<bool>> visi(1000, vector<bool> (1000));
vector<int> dx = {1, -1, 0, 0}, dy = {0 , 0, 1, -1};

void dfs(int x, int y){
    visi[x][y] = 1;
    fore(i, 4){
        int xx = x + dx[i], yy = y + dy[i];
        if(0 <= xx && xx < N && 0 <= yy && yy < M && !visi[xx][yy]){
            dfs(xx, yy);
        }
    }
}
int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> N >> M;
    fore(i, N){
        fore(j, M){
            char c;
            cin >> c;
            if(c == '#') visi[i][j] = 1;
            else visi[i][j] = 0;
        }
    }
    fore(i, N){
        fore(j, M){
            if(!visi[i][j]){
                dfs(i, j);
                res++;
            }
        }
    }
    cout << res << endl;
    return 0;   
}
