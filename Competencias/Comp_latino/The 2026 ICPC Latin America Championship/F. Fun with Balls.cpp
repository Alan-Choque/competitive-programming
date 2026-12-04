/**
 * Author: Alan Choque / zoryn
 * Task: F. Fun with Balls
 * Date: 3/7/2026 6:26:01 PM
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
#define out for(auto &i : v) cout << i << " ";
#define all(v) v.begin(), v.end()
#define rall(v) v.rbegin(), v.rend()
#define fore(i, n) for(int i = 0; i < n; i++)
#define foree(i, n) for(int i = n - 1; i >= 0; i--)
#define forei(it, v) for(auto it = v.begin(); it != v.end(); it++)
#define SIZE(v) (int)v.size()

struct DSU{
    vi p, sz;
    DSU(int n = 0){init(n);}
    void init(int n){
        p.resize(n);
        sz.assign(n ,1);
        iota(p.begin(), p.end(), 0);
    }
    int find(int x){
        return p[x] == x ? x : p[x] = find(p[x]);
    }
    void unite(int a, int b){
        a = find(a), b = find(b);
        if(a == b)return;
        if(sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
    }
    int size(int x){
        return sz[find(x)];
    }
};

struct Bola{
    int x, y, color;
};

int idd[110][25];

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    vi c(n);
    in(c);
    int capas = 0;
    while(capas*(capas + 1) / 2 < n) capas++;
    const int OFF = 50;
    int dx[6] = {-2, 2, -1, 1, -1, 1};
    int dy[6] = {0, 0, -1, -1, 1, 1};
    int res = 1;
    int mask = 1 << max(0, capas - 1);
    fore(i, mask){
        memset(idd, -1, sizeof(idd));
        vector<Bola> a;
        a.reserve(n);
        a.pb({0, 0, c[0]});
        idd[OFF][0] = 0;
        int act = 1;
        int lx = 0, rx = 0;
        for(int capa = 2; capa <= capas && act < n; capa++){
            int sid = (i >> (capa - 2)) & 1;
            int q = min(capa, n - act);
            fore(p , q){
                int x, y = p;
                if(sid == 0) x = lx - 2 + p;
                else x = rx + 2 - p;
                a.pb({x, y, c[act]});
                idd[x + OFF][y] = SIZE(a) - 1;
                act++;
            }
            if(q == capa){
                if(sid == 0) lx -= 2;
                else rx += 2;
            }else break;
        }
        DSU dsu(SIZE(a));
        fore(sd, SIZE(a)){
            for(int j = 0; j < 6; j++){
                int nx = a[sd].x + dx[j];
                int ny = a[sd].y + dy[j];
                if(nx + OFF < 0 || nx + OFF >= 110) continue;
                if(ny < 0 || ny >= 25) continue;
                int s = idd[nx + OFF][ny];
                if(s == -1 || s >= sd){
                    continue;
                }
                if(a[sd].color == a[s].color) dsu.unite(sd, s);
            }
        }
        fore(po, SIZE(a)){
            res = max(res, dsu.sz[dsu.find(po)]);
        }
    }
    cout << res << endl;
    return 0;
}
