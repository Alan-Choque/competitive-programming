/**
 * Author: Alan Choque / lounger
 * Task: Nested Ranges Count
 * Date: 6/30/2026 1:19:13 AM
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
    int n;
    cin >> n;
    vector<array<ll, 3>> a(n);
    vl comp;
    fore(i, n){
        ll l, r;
        cin >> l >> r;
        a[i] = {l, r, i};
        comp.pb(r);
    }
    sort(all(comp));
    comp.erase(unique(all(comp)), comp.end());  
    sort(all(a), [](array<ll, 3> x, array<ll, 3> y){
            if(x[0] == y[0]) return x[1] > y[1];
            return x[0] < y[0];
            });
    vi contiene(n, 0), contenido(n, 0);
    vi bit(SIZE(comp) + 2, 0);
    auto add = [&](int idx, int val){
        while(idx < SIZE(bit)){
            bit[idx] += val;
            idx += idx & -idx;
        }
    };
    auto query = [&](int idx){
        int res = 0;
        while(idx > 0){
            res += bit[idx];
            idx -= idx & -idx;
        }
        return res;
    };
    foree(i, n){
        ll r = a[i][1];
        int id = a[i][2];
        int pos = lower_bound(all(comp), r) - comp.begin() + 1;
        contiene[id] = query(pos);
        add(pos, 1);
    }
    fill(all(bit), 0);
    fore(i, n){
        ll r = a[i][1];
        int id = a[i][2];
        int pos = lower_bound(all(comp), r) - comp.begin() + 1;
        int vistos = i;
        contenido[id] = vistos - query(pos - 1);
        add(pos, 1);
    }
    out(contiene);
    cout << '\n';
    out(contenido);
    cout << '\n';
}
