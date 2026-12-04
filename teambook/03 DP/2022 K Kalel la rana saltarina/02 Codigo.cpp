#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000000LL;
int K;
using Poly = vector<ll>;
Poly multiplyPoly(const Poly& a, const Poly& b) {
    if (a.empty() || b.empty()) return {};
    int sz = min(K + 1, (int)a.size() + (int)b.size() - 1);
    Poly c(sz, 0);
    for (int i = 0; i < (int)a.size(); ++i) {
        int lim = min((int)b.size(), K - i + 1);
        for (int j = 0; j < lim; ++j) {
            c[i + j] = (c[i + j] + a[i] * b[j]) % MOD;
        }
    }
    return c;
}
void addPoly(Poly& a, const Poly& b) {
    if (b.empty()) return;
    if (a.size() < b.size()) a.resize(b.size(), 0);
    for (int i = 0; i < (int)b.size(); ++i) {
        a[i] += b[i];
        if (a[i] >= MOD) a[i] -= MOD;
    }
}
struct Matrix {
    Poly a[10][10];
};
Matrix multiplyMatrix(const Matrix& A, const Matrix& B) {
    Matrix C;
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 10; ++j) {
            if (A.a[i][j].empty()) continue;
            for (int k = 0; k < 10; ++k) {
                if (B.a[j][k].empty()) continue;
                addPoly(
                    C.a[i][k],
                    multiplyPoly(A.a[i][j], B.a[j][k])
                );
            }
        }
    }
    return C;
}
array<Poly,10> multiplyVector(
    const array<Poly,10>& v,
    const Matrix& A
) {
    array<Poly,10> res;
    for (int i = 0; i < 10; ++i) {
        if (v[i].empty()) continue;
        for (int j = 0; j < 10; ++j) {
            if (A.a[i][j].empty()) continue;
            addPoly(
                res[j],
                multiplyPoly(v[i], A.a[i][j])
            );
        }
    }
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    int M;
    cin >> N >> M >> K;
    Matrix trans;
    for (int i = 0; i < 9; ++i) {
        trans.a[i + 1][i] = Poly{1};
    }
    for (int d = 1; d <= 10; ++d) {
        trans.a[10 - d][9].assign(K + 1, 0);
    }
    for (int i = 0; i < M; ++i) {
        int d, p;
        cin >> d >> p;
        ll &x = trans.a[10 - d][9][p];
        ++x;
        if (x == MOD) x = 0;
    }
    array<Poly,10> state;
    state[9] = Poly{1};
    long long steps = N - 1;
    while (steps > 0) {
        if (steps & 1LL) {
            state = multiplyVector(state, trans);
        }
        steps >>= 1LL;
        if (steps > 0) {
            trans = multiplyMatrix(trans, trans);
        }
    }
    if ((int)state[9].size() < K + 1) {
        state[9].resize(K + 1, 0);
    }
    ll ans = 0;
    for (int e = 0; e <= K; ++e) {
        ans += state[9][e];
        if (ans >= MOD) ans -= MOD;
    }
    cout << ans << '\n';
}