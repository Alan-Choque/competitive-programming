#include <bits/stdc++.h>
using namespace std;
const int MOD = 10000;
struct Matrix {
    int n;
    vector<vector<int>> a;
    Matrix(int n = 0, bool identity = false)
        : n(n), a(n, vector<int>(n, 0)) {
        if (identity) {
            for (int i = 0; i < n; ++i) a[i][i] = 1;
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
                    (C.a[i][j] + A.a[i][k] * B.a[k][j]) % MOD;
            }
        }
    }
    return C;
}
Matrix power(Matrix A, long long e) {
    Matrix R(A.n, true);
    while (e) {
        if (e & 1) R = multiply(R, A);
        A = multiply(A, A);
        e >>= 1;
    }
    return R;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    long long L;
    cin >> N >> L;
    int S, T;
    cin >> S >> T;
    --S;
    --T;
    Matrix A(N);
    for (int i = 0; i < N; ++i) {
        for (int b = 0; b < 4; ++b) {
            int v;
            cin >> v;
            --v;
            A.a[i][v] = (A.a[i][v] + 1) % MOD;
        }
    }
    Matrix R = power(A, L);
    cout << R.a[S][T] % MOD << '\n';
}