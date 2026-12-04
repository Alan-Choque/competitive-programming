/**
 * Author: Alan Choque / lounger
 * Task: A - Darker and Darker
 * Date: 9/12/2026 11:43:37 PM
 * "Code beyond limits, Road to World Finals."
 */
#include <algorithm>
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
    vector<string> s(n);
    queue<pii> q;
    vvi dist(n, vi(m, 1e9));
    fore(i, n){
        cin >> s[i];
        fore(j, m){
            if(s[i][j] == '#'){
                q.push({i, j});
                dist[i][j] = 0;
            }
        }
    }
    vi dx = {1, -1, 0, 0};
    vi dy = {0, 0, 1, -1};
    while(!q.empty()){
        auto [x, y] = q.front();
        q.pop();
        fore(i, 4){
            int nx = x + dx[i];
            int ny = y + dy[i];
            if(nx < 0 || ny < 0 || nx >= n || ny >= m) continue;
            if(dist[nx][ny] != 1e9) continue;
            if(dist[nx][ny] == '#') continue;
            dist[nx][ny] = dist[x][y] + 1;
            q.push({nx, ny});
        }
    }
    int res = 0;
    fore(i, n){
        res = max(res, *max_element(all(dist[i])));
    }
    cout << res << endl;
}
