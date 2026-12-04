/**
 * Author: Alan Choque / lounger
 * Task: I. runnerups
 * Date: 7/17/2026 3:53:52 PM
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

ll tri(ll x) {
    return x * (x + 1) / 2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    map<ll, vi, greater<ll>> posi;
    for(int i = 1; i <= n; i++) {
        ll x;
        cin >> x;
        posi[x].push_back(i);
    }
    set<int> acti;
    acti.insert(0);
    acti.insert(n + 1);
    ll total = 1LL * n * (n + 1) / 2;
    ll cact = total;
    ll acti1 = 0;
    ll res = 0;
    auto con = [&](set<int>::iterator it) -> ll {
        if(*it == 0 || *it == n + 1) return 0;
        auto izq = prev(it);
        auto der = next(it);
        return 1LL * (*it - *izq) * (*der - *it);
    };
    for(auto &[v, idx] : posi) {
        ll antes = total - cact - acti1;
        for(int pos : idx) {
            auto der = acti.lower_bound(pos);
            auto izq = prev(der);
            int l = *izq;
            int r = *der;
            if(l != 0)
                acti1 -= con(izq);
            if(r != n + 1)
                acti1 -= con(der);
            cact -= tri(r - l - 1);
            cact += tri(pos - l - 1);
            cact += tri(r - pos - 1);
            auto act = acti.insert(pos).first;
            izq = prev(act);
            der = next(act);
            if(*izq != 0)
                acti1 += con(izq);
            acti1 += con(act);
            if(*der != n + 1)
                acti1 += con(der);
        }
        ll aft = total - cact - acti1;
        res += v * (aft - antes);
    }
    cout << res << '\n';
    return 0;
}
