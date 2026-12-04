/**
 * Author: Alan Choque / lounger
 * Task: Collecting Numbers II
 * Date: 6/14/2026 8:07:11 PM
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
    vi a(n + 1);
    vi pos(n + 1);
    for(int i = 1; i <= n; i++){
        cin >> a[i];
        pos[a[i]] = i;
    }
    int res = 1;
    for(int i = 1; i <= n - 1; i++){
        if(pos[i] > pos[i + 1]) res++;
    }
    auto malo = [&](int x){
        if(x < 1 || x >= n) return false;
        return pos[x] > pos[x + 1];
    };
    while(m--){
        int l, r;
        cin >> l >> r;
        int x = a[l];
        int y = a[r];
        vi v;
        v.pb(x - 1); v.pb(x); v.pb(y - 1); v.pb(y);
        sort(all(v));
        v.erase(unique(all(v)), v.end());
        for(auto i : v){
            res -= malo(i);
        }
        swap(a[l], a[r]);
        pos[x] = r;
        pos[y] = l;
        for(auto i : v){
            res += malo(i);
        }
        cout << res << endl;
    }
    return 0;
}
