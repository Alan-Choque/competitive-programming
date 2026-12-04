/**
 * Author: Alan Choque / lounger
 * Task: E. Minimax Problem
 * Date: 7/22/2026 4:09:10 PM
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
vvi a;
pii res;

bool ok(int valor){
    int total = 1 << m;
    vi id(total, -1);
    fore(i, n){
        int mascara = 0;
        fore(j, m){
            if(a[i][j] >= valor){
                mascara |= (1 << j);
            }
        }
        id[mascara] = i;
    }
    int comp = total - 1;
    fore(x, total){
        if(id[x] == -1) continue;
        fore(y, total){
            if(id[y] == -1) continue;
            if((x | y) == comp){
                res = {id[x], id[y]};
                return true;
            }
        }
    }
    return false;
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> m;
    a.assign(n, vi(m));
    fore(i, n){
        fore(j, m){
            cin >> a[i][j];
        }
    }
    int lo = 0;
    int hi = 1e9;
    while(lo < hi){
        int mid = (lo + hi + 1) >> 1;
        if(ok(mid)){
            lo = mid;
        }else{
            hi = mid - 1;
        }
    }
    ok(lo);
    cout << res.ff + 1 << " " << res.ss + 1 << endl;
}
