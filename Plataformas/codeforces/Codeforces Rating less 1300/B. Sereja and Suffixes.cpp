/**
 * Author: Alan Choque / lounger
 * Task: B. Sereja and Suffixes
 * Date: 6/3/2026 10:15:44 PM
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

const int MAXN = 100001;

int n, m;
vi a;
vi vis(MAXN, 0);
vi suffi;

void build(){
    int res = 0;
    foree(i, n){
        if(vis[a[i]] != 1){
            vis[a[i]] = 1;
            res++;
        }
        suffi[i] = res;
    }
}

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    cin >> n >> m;
    a.resize(n); suffi.resize(n);
    in(a);
    build();
    while(m--){
        int l;
        cin >> l;
        cout << suffi[--l] << '\n';
    }
    return 0;
}
