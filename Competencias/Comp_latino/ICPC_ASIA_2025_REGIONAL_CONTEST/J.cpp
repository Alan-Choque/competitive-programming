#include <bits/stdc++.h>
using namespace std;

struct Dsu {
    int n;
    vector<int> par, tam, der, k, ult;
    Dsu(int n): n(n), par(n+1), tam(n+1,1), der(n+1), k(n+1), ult(n+1,1) {
        for (int i = 1; i <= n; i++) {
            par[i] = i;
            der[i] = i;
        }
    }
    int f(int x) {
        if (par[x] == x) return x;
        return par[x] = f(par[x]);
    }
    void unir(int a, int b, int y) {
        a = f(a);
        b = f(b);
        if (a == b) return;
        if (tam[a] < tam[b]) swap(a, b);
        par[b] = a;
        tam[a] += tam[b];
        der[a] = max(der[a], der[b]);
        k[a] += k[b];
        ult[a] = y;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<int> a(n+1), h(n+1);
    for (int i = 1; i <= n; i++) cin >> a[i];
    for (int i = 1; i <= n-1; i++) cin >> h[i];

    int maxa = 0;
    for (int i = 1; i <= n; i++) maxa = max(maxa, a[i]);
    if (maxa == 0) {
        for (int i = 1; i <= n; i++) {
            cout << 0 << (i == n ? '\n' : ' ');
        }
        return 0;
    }

    Dsu dsu(n);
    for (int i = 1; i <= n; i++) {
        if (a[i] >= 1) dsu.k[i] = 1;
        else dsu.k[i] = 0;
        dsu.ult[i] = 1;
    }

    for (int i = 1; i <= n-1; i++) {
        if (h[i] == 0 && maxa >= 1) {
            dsu.unir(i, i+1, 1);
        }
    }

    vector<vector<int>> muere(maxa+2), une(maxa+2);
    for (int i = 1; i <= n; i++) {
        if (a[i] >= 1) {
            int y = a[i] + 1;
            if (y <= maxa + 1) muere[y].push_back(i);
        }
    }
    for (int i = 1; i <= n-1; i++) {
        if (h[i] > 0 && h[i] <= maxa) {
            int y = h[i] + 1;
            une[y].push_back(i);
        }
    }

    vector<long long> dif(n+3, 0);

    auto agrega = [&](int r, int y) {
        r = dsu.f(r);
        if (dsu.ult[r] >= y) return;
        if (dsu.k[r] > 0) {
            long long filas = (long long)y - dsu.ult[r];
            int R = dsu.der[r];
            int K = dsu.k[r];
            int L = R - K + 1;
            dif[L] += filas;
            dif[R+1] -= filas;
        }
        dsu.ult[r] = y;
    };

    for (int y = 2; y <= maxa + 1; y++) {
        for (int c : muere[y]) {
            int r = dsu.f(c);
            agrega(r, y);
            r = dsu.f(c);
            dsu.k[r]--;
        }
        for (int i : une[y]) {
            int u = dsu.f(i);
            int v = dsu.f(i+1);
            if (u == v) continue;
            agrega(u, y);
            agrega(v, y);
            u = dsu.f(i);
            v = dsu.f(i+1);
            if (u == v) continue;
            if (dsu.tam[u] < dsu.tam[v]) swap(u, v);
            dsu.unir(u, v, y);
        }
    }

    for (int i = 1; i <= n; i++) {
        if (dsu.f(i) == i) {
            agrega(i, maxa + 1);
        }
    }

    vector<long long> res(n+1, 0);
    long long cur = 0;
    for (int i = 1; i <= n; i++) {
        cur += dif[i];
        res[i] = cur;
    }

    for (int i = 1; i <= n; i++) {
        cout << res[i] << (i == n ? '\n' : ' ');
    }

    return 0;
}
