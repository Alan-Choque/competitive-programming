/**
 * Author: Alan Choque / lounger
 * Task: D. Police Stations
 * Date: 7/14/2026 6:53:06 PM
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

const ll NEG = -(1LL << 60);

struct Fenwick{
    int n;
    vl bit;
    Fenwick(int n = 0){
        this->n = n;
        bit.assign(n + 1, NEG);
    }
    void update(int i, ll val){
        for(; i <= n; i += i & -i)
            bit[i] = max(bit[i], val);
    }
    ll query(int i){
        ll res = NEG;
        for(; i > 0; i -= i & -i)
            res = max(res, bit[i]);
        return res;
    }
};

struct Estacion{
    ll l, r, c, x;
};

int main(){
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int t;
    cin >> t;
    while(t--){
        int n, k;
        cin >> n >> k;
        vl p(n), a(n), c(n), x(n);
        for(ll &v : p) cin >> v;
        for(ll &v : a) cin >> v;
        for(ll &v : c) cin >> v;
        for(ll &v : x) cin >> v;
        vector<Estacion> e(n);
        vl valores;
        fore(i, n){
            e[i] = {p[i] - a[i], p[i] + a[i], c[i],x[i]};
            valores.push_back(c[i]);
        }
        sort(all(valores));
        valores.erase(unique(all(valores)), valores.end());
        int m = valores.size();
        vi porL(n), porR(n);
        iota(all(porL), 0);
        iota(all(porR), 0);
        sort(all(porL), [&](int i, int j){
            return e[i].l < e[j].l;
        });
        sort(all(porR), [&](int i, int j){
            return e[i].r < e[j].r;
        });
        vl dp(n), nuevo(n, NEG);
        ll res = 0;
        fore(i, n){
            dp[i] = e[i].c;
            res = max(res, dp[i]);
        }
        for(int usados = 2; usados <= min(k, n); usados++){
            Fenwick menores(m), mayores(m);
            int ptr = 0;
            bool existe = false;
            for(int i : porL){
                while(ptr < n && e[porR[ptr]].r < e[i].l){
                    int j = porR[ptr++];
                    if(dp[j] != NEG){
                        int pos = lower_bound(all(valores), e[j].c) - valores.begin() + 1;
                        menores.update(pos, dp[j]);
                        mayores.update(m - pos + 1, dp[j]);
                    }
                }
                ll mejor = NEG;
                int posMenor = upper_bound(all(valores),e[i].c - e[i].x) - valores.begin();
                mejor = max(mejor, menores.query(posMenor));
                int posMayor = lower_bound(all(valores),e[i].c + e[i].x) - valores.begin();
                if(posMayor < m)
                    mejor = max(mejor,mayores.query(m - posMayor));
                if(mejor != NEG){
                    nuevo[i] = mejor + e[i].c;
                    res = max(res, nuevo[i]);
                    existe = true;
                }
            }
            if(!existe) break;
            dp.swap(nuevo);
            fill(all(nuevo), NEG);
        }
        cout << res << '\n';
    }
    return 0;
}
