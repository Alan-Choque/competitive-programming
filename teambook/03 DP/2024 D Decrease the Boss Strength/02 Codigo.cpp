#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
struct Matrix {
    int n;
    vector<vector<ll>> a;
    Matrix(int n = 0, bool ident = false)
        : n(n), a(n, vector<ll>(n, 0)) {
        if (ident) {
            for (int i = 0; i < n; ++i) a[i][i] = 1;
        }
    }
};
Matrix multiply(const Matrix& A, const Matrix& B) {
    int n = A.n;
    Matrix C(n);
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            ll x = A.a[i][k];
            if (!x) continue;
            for (int j = 0; j < n; ++j) {
                C.a[i][j] =
                    (C.a[i][j] + x * B.a[k][j]) % MOD;
            }
        }
    }
    return C;
}
vector<ll> multiply(const Matrix& A, const vector<ll>& v) {
    int n = A.n;
    vector<ll> r(n, 0);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            r[i] = (r[i] + A.a[i][j] * v[j]) % MOD;
        }
    }
    return r;
}
Matrix leftTransition(
    const vector<ll>& coef,
    const Matrix& P
) {
    int n = P.n;
    Matrix R(n);
    for (int j = 0; j < n; ++j) {
        ll s = 0;
        for (int k = 0; k < n; ++k) {
            s = (s + coef[k] * P.a[k][j]) % MOD;
        }
        R.a[0][j] = s;
    }
    for (int i = 1; i < n; ++i) {
        R.a[i] = P.a[i - 1];
    }
    return R;
}
void applyTransition(
    const vector<ll>& coef,
    vector<ll>& v
) {
    int n = (int)v.size();
    ll first = 0;
    for (int i = 0; i < n; ++i) {
        first = (first + coef[i] * v[i]) % MOD;
    }
    for (int i = n - 1; i >= 1; --i) {
        v[i] = v[i - 1];
    }
    v[0] = first;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    unsigned long long N;
    int M;
    cin >> N; cin >> M;
    vector<pair<int,int>> spells(M);
    int D = 0;
    for (auto &[a, b] : spells) {
        cin >> a >> b;
        D = max(D, a);
    }
    const int LOG = 61;
    vector<vector<ll>> coef(LOG, vector<ll>(D, 0));
    for (auto [a, b] : spells) {
        if (b < LOG) {
            coef[b][a - 1]++;
            if (coef[b][a - 1] == MOD) coef[b][a - 1] = 0;
        }
    }
    for (int b = 1; b < LOG; ++b) {
        for (int a = 0; a < D; ++a) {
            coef[b][a] += coef[b - 1][a];
            if (coef[b][a] >= MOD) coef[b][a] -= MOD;
        }
    }
    vector<Matrix> pref;
    pref.reserve(LOG + 1);
    pref.emplace_back(D, true); // transitions from 1 to 2^0-1 = empty
    for (int k = 0; k < LOG; ++k) {
        Matrix middleThenPrefix = leftTransition(coef[k], pref[k]);
        // Q_{k+1} = Q_k * T_k * Q_k.
        pref.push_back(multiply(pref[k], middleThenPrefix));
    }
    vector<ll> state(D, 0);
    state[0] = 1; // f(0)=1, f(negative)=0
    unsigned long long rem = N;
    while (rem > 0) {
        int k = 63 - __builtin_clzll(rem);
        state = multiply(pref[k], state);
        applyTransition(coef[k], state);
        rem -= (1ULL << k);
    }
    cout << state[0] % MOD << '\n';
}