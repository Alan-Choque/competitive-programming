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
    int n;
    cin >> n;
    vvi g(100001);
    fore(i, n){
        int s, c;
        cin >> s >> c;
        g[s].pb(c);
    }
    double res = 0.0;
    for(int i = 1; i <= 100000; i++){
        if(g[i].empty()) continue;
        sort(all(g[i]));
        fore(j, SIZE(g[i])/ 2){
            res += log((double)g[i][SIZE(g[i]) -1 - j]);
            res -= log((double)g[i][j]);
        }
    }
    cout << fixed << setprecision(10) << res << endl;
}
