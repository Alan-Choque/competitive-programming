/**
 * Author: Alan Choque / lounger
 * Task: J. Daunting device
 * Date: 7/24/2026 10:05:15 AM
 * "Code beyond limits, Road to World Finals."
 */
#include <algorithm>
#include<bits/stdc++.h>
#include <cmath>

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

struct Intervalos{
    int L;
    map<int, pii> seg;
    using Iter = map<int, pii>::iterator;
    Intervalos(int L) : L(L){
        seg[0] = {L - 1, 1};
    }
    Iter split(int pos){
        if(pos >= L){
            return seg.end();
        }
        auto it = prev(seg.upper_bound(pos));
        int inicio = it->ff;
        int final = it->ss.ff;
        int color = it->ss.ss;
        if(inicio == pos){
            return it;
        }
        it->ss.ff = pos - 1;
        return seg.emplace(pos, mp(final, color)).ff;
    }
    void asignar(int l, int r, int x, vl & frec){
        auto itR = split(r + 1);
        auto itL = split(l);
        for(auto it = itL; it != itR;){
            int inicio = it ->ff;
            int final = it->ss.ff;
            int color = it->ss.ss;
            ll longitud = final - inicio + 1LL;
            frec[color] -= longitud;
            it = seg.erase(it);
        }
        seg[l] = {r, x};
        frec[x] += r - l + 1LL;
    }
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    ll l, c, n;
    cin >> l >> c >> n;
    vl frec(c + 1, 0);
    frec[1] = l;
    Intervalos cinta(l);
    fore(i, n){
        ll p, x, a, b;
        cin >> p >> x >> a >> b;
        ll s = frec[p];
        ll aux = s + b;
        ll m1 = (a + s * s) % l;
        ll m2 = (a + aux * aux) % l;
        ll mini = min(m2, m1);
        ll maxi = max(m2, m1);
        cinta.asignar(mini, maxi, (int)x, frec);
    }
    ll res = *max_element(frec.begin() + 1, frec.end());
    cout << res << endl;
}
