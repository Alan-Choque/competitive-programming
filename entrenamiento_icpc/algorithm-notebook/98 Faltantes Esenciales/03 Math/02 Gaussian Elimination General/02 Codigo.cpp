#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll MOD;
ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}
// Devuelve:
// -1 = sin solucion
//  0 = multiples soluciones
//  1 = unica solucion
int gaussian(
    vector<vector<ll>> a,
    vector<ll>& ans
) {
    int n = (int)a.size();
    int m = (int)a[0].size() - 1;
    vector<int> where(m, -1);
    int row = 0;
    for (int col = 0; col < m && row < n; ++col) {
        int sel = -1;
        for (int i = row; i < n; ++i) {
            if (a[i][col] % MOD != 0) {
                sel = i;
                break;
            }
        }
        if (sel == -1) continue;
        swap(a[sel], a[row]);
        where[col] = row;
        ll inv = modpow(a[row][col] % MOD, MOD - 2);
        for (int j = col; j <= m; ++j) {
            a[row][j] = a[row][j] * inv % MOD;
        }
        for (int i = 0; i < n; ++i) {
            if (i == row) continue;
            if (a[i][col] == 0) continue;
            ll factor = a[i][col];
            for (int j = col; j <= m; ++j) {
                a[i][j] =
                    (a[i][j] - factor * a[row][j]) % MOD;
                if (a[i][j] < 0) a[i][j] += MOD;
            }
        }
        ++row;
    }
    for (int i = 0; i < n; ++i) {
        bool allZero = true;
        for (int j = 0; j < m; ++j) {
            if (a[i][j] != 0) {
                allZero = false;
                break;
            }
        }
        if (allZero && a[i][m] != 0) {
            return -1;
        }
    }
    ans.assign(m, 0);
    for (int j = 0; j < m; ++j) {
        if (where[j] != -1) {
            ans[j] = a[where[j]][m];
        }
    }
    for (int j = 0; j < m; ++j) {
        if (where[j] == -1) {
            return 0;
        }
    }
    return 1;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m >> MOD;
    vector<vector<ll>> a(
        n,
        vector<ll>(m + 1)
    );
    for (auto &row : a) {
        for (ll &x : row) {
            cin >> x;
            x %= MOD;
            if (x < 0) x += MOD;
        }
    }
    vector<ll> ans;
    int type = gaussian(a, ans);
    if (type == -1) {
        cout << "NO SOLUTION\n";
    } else {
        cout << (type == 1 ? "UNIQUE\n" : "MULTIPLE\n");
        for (ll x : ans) {
            cout << x << ' ';
        }
        cout << '\n';
    }
    return 0;
}