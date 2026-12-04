#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
struct Matrix {
    int n;
    vector<vector<ll>> a;
    Matrix(int n, bool identity = false)
        : n(n), a(n, vector<ll>(n, 0)) {
        if (identity) {
            for (int i = 0; i < n; ++i) {
                a[i][i] = 1;
            }
        }
    }
};
Matrix multiply(const Matrix& A, const Matrix& B) {
    int n = A.n;
    Matrix C(n);
    for (int i = 0; i < n; ++i) {
        for (int k = 0; k < n; ++k) {
            if (A.a[i][k] == 0) continue;
            for (int j = 0; j < n; ++j) {
                C.a[i][j] =
                    (C.a[i][j] +
                     A.a[i][k] * B.a[k][j]) % MOD;
            }
        }
    }
    return C;
}
Matrix power(Matrix A, unsigned long long e) {
    Matrix R(A.n, true);
    while (e) {
        if (e & 1ULL) R = multiply(R, A);
        A = multiply(A, A);
        e >>= 1ULL;
    }
    return R;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    unsigned long long n;
    cin >> n;
    if (n == 0) {
        cout << 0 << '\n';
        return 0;
    }
    Matrix T(2);
    T.a = {
        {1, 1},
        {1, 0}
    };
    Matrix P = power(T, n - 1);
    // [F1, F0] = [1, 0]
    cout << P.a[0][0] % MOD << '\n';
    return 0;
}