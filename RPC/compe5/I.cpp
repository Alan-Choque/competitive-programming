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
    int r, c;
    cin >> r >> c;
    vector<string> a(r);
    fore(i, r) cin >> a[i];
    vii res;
    vi dx = {-1,-1,-1,0,0,1,1,1};
    vi dy = {-1,0,1,-1,1,-1,0,1};
    fore(i, r){
        fore(j, c){
            if(a[i][j] != '0') continue;
            bool ok = true;
            fore(k, 8){
                int ni = i + dx[k], nj = j + dy[k];
                if(ni < 0 || ni >= r || nj < 0 || nj >= c || a[ni][nj] != 'O') ok = false;
            }
            if(ok) res.pb({i + 1, j + 1});
        }
    }
    if(res.empty()) cout << "Oh no!\n";
    else if(SIZE(res) > 1) cout << "Oh no! " << SIZE(res) << " locations\n";
    else cout << res[0].ff << " " << res[0].ss << endl;
}

