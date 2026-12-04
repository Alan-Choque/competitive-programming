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
    vector<pii> p(3);
    fore(i, 3){
        cin >> p[i].ff >> p[i].ss;
    }
    vi sx, sy;
    fore(i , 3){
        sx.pb(p[i].ff);
        sy.pb(p[i].ss);
    }
    sort(all(sx));
    sort(all(sy));
    int lx = sx[0];
    int rx = sx[2];
    int my = sy[1];
    vector<array<int, 4>> res;
    if(lx != rx){
        res.pb({lx, my, rx, my});
    }
    fore(i, 3){
        int x = p[i].ff;
        int y = p[i].ss;
        if(y != my){
            res.pb({x, y, x, my});
        }
    }
    cout << SIZE(res) << endl;
    for(auto s : res){
        cout << s[0] << " " << s[1] << " " <<  s[2] << " " << s[3] << endl;
    }
    return 0;
}

