/**
 * Author: Alan Choque / lounger
 * Task:  L. Repetitive Routes
 * Date: 06/13/2026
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

struct Fenwick{
    int n;
    vi bit;
    Fenwick(int n = 0): n(n), bit(n + 1, 0){}
    void add(int i, int val){
        for(; i <= n; i += i & -i) bit[i] += val;
    }
    int sum(int i){
        int r = 0;
        for(; i > 0; i -= i & -i) r += bit[i];
        return r;
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int n;
    cin >> n;
    int N = 2 * n;
    vector<int> l(n + 1, 0), r(n + 1, 0), loc(N + 1), previo(N + 1);
    unordered_map<int,int> ulti;
    for(int i = 1; i <= N; i++){
        int c, x;
        cin >> c >> x;
        loc[i] = x;
        if(!l[c]) l[c] = i;
        else r[c] = i;
        previo[i] = ulti.count(x) ? ulti[x] : 0;
        ulti[x] = i;
    }
    vector<pair<int,int>> inter;
    for(int c = 1; c <= n; c++) inter.push_back({l[c], r[c]});
    sort(inter.begin(), inter.end());
    vector<pair<int,int>> q;
    for(int t = 1; t <= N; t++){
        if(previo[t] > 0) q.push_back({previo[t], t});
    }
    sort(q.begin(), q.end());
    Fenwick fw(N);
    ll res = 0;
    int ptr = 0, activos = 0;
    for(auto [p, t] : q){
        while(ptr < n && inter[ptr].first <= p){
            fw.add(inter[ptr].second, 1);
            activos++;
            ptr++;
        }
        res += activos - fw.sum(t - 1);
    }
    cout << res << '\n';
}


