/**
 * Author: Alan Choque / lounger
 * Task: H. Division and Union
 * Date: 7/22/2026 2:27:44 PM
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

struct Segmento {
    int l, r, id;
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int t;
    cin >> t;
    while(t--) {
        int n;
        cin >> n;
        vector<Segmento> a(n);
        vector<int> res(n, 2);
        for(int i = 0; i < n; i++) {
            cin >> a[i].l >> a[i].r;
            a[i].id = i;
        }
        sort(a.begin(), a.end(), [](Segmento x, Segmento y) {
            return x.l < y.l;
        });
        int mx = a[0].r;
        int corte = -1;
        for(int i = 0; i + 1 < n; i++) {
            mx = max(mx, a[i].r);
            if(mx < a[i + 1].l) {
                corte = i;
                break;
            }
        }
        if(corte == -1) {
            cout << -1 << '\n';
            continue;
        }
        for(int i = 0; i <= corte; i++) {
            res[a[i].id] = 1;
        }
        for(int x : res) cout << x << ' ';
        cout << '\n';
    }

    return 0;
}
