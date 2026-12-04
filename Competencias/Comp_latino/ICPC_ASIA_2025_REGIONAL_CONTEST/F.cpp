#include <bits/stdc++.h>
using namespace std;

struct E {
    int c, u, v;
};

struct Dsu {
    int n;
    vector<int> par, tam;
    Dsu(int n) : n(n), par(n), tam(n, 1) {
        for (int i = 0; i < n; i++) par[i] = i;
    }
    int f(int x) {
        if (par[x] == x) return x;
        return par[x] = f(par[x]);
    }
    bool unir(int a, int b) {
        a = f(a);
        b = f(b);
        if (a == b) return false;
        if (tam[a] < tam[b]) swap(a, b);
        par[b] = a;
        tam[a] += tam[b];
        return true;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) return 0;
    vector<int> p(n);
    for (int i = 0; i < n; i++) cin >> p[i];

    vector<E> ar;
    ar.reserve(n * 40);

    vector<pair<int,int>> cur, sig;
    cur.reserve(40);
    sig.reserve(40);

    for (int i = 0; i < n; i++) {
        sig.clear();
        sig.push_back({p[i], i});
        for (auto &par : cur) {
            int g = std::gcd(par.first, p[i]);
            if (g == sig.back().first) {
                if (par.second < sig.back().second) sig.back().second = par.second;
            } else {
                sig.push_back({g, par.second});
            }
        }
        cur.swap(sig);
        int m = (int)cur.size();
        for (int j = 0; j < m; j++) {
            int l = cur[j].second;
            int der = (j == 0 ? i : cur[j - 1].second - 1);
            int rfin = min(der, i - 1);
            if (l > rfin) continue;
            int g = cur[j].first;
            if (l < i) ar.push_back({g, l, i});
            if (rfin != l && rfin < i) ar.push_back({g, rfin, i});
        }
    }

    vector<int> q(n);
    for (int i = 0; i < n; i++) q[i] = p[n - 1 - i];

    cur.clear();
    sig.clear();

    for (int i = 0; i < n; i++) {
        sig.clear();
        sig.push_back({q[i], i});
        for (auto &par : cur) {
            int g = std::gcd(par.first, q[i]);
            if (g == sig.back().first) {
                if (par.second < sig.back().second) sig.back().second = par.second;
            } else {
                sig.push_back({g, par.second});
            }
        }
        cur.swap(sig);
        int m = (int)cur.size();
        int L = n - 1 - i;
        for (int j = 0; j < m; j++) {
            int li = cur[j].second;
            int der = (j == 0 ? i : cur[j - 1].second - 1);
            int rfin = der;
            if (li > rfin) continue;
            int g = cur[j].first;
            int Rmin = n - 1 - rfin;
            int Rmax = n - 1 - li;
            if (Rmin <= L) Rmin = L + 1;
            if (Rmin > Rmax) continue;
            int R1 = Rmin;
            int R2 = Rmax;
            if (L < R1) ar.push_back({g, L, R1});
            if (R2 != R1 && L < R2) ar.push_back({g, L, R2});
        }
    }

    sort(ar.begin(), ar.end(), [](const E &a, const E &b) {
        return a.c < b.c;
    });

    Dsu dsu(n);
    long long res = 0;
    int cnt = 0;
    for (auto &e : ar) {
        if (dsu.unir(e.u, e.v)) {
            res += e.c;
            cnt++;
            if (cnt == n - 1) break;
        }
    }

    cout << res << '\n';
    return 0;
}
