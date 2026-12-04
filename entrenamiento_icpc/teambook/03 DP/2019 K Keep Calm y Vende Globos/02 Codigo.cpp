#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
struct Matrix {
    ll a[4][4]{};
};
Matrix multiply(const Matrix& A, const Matrix& B) {
    Matrix C;
    for (int i = 0; i < 4; ++i) {
        for (int k = 0; k < 4; ++k) {
            if (A.a[i][k] == 0) continue;
            for (int j = 0; j < 4; ++j) {
                C.a[i][j] =
                    (C.a[i][j] + A.a[i][k] * B.a[k][j]) % MOD;
            }
        }
    }
    return C;
}
Matrix power(Matrix A, long long e) {
    Matrix R;
    for (int i = 0; i < 4; ++i) {
        R.a[i][i] = 1;
    }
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
    long long n;
    cin >> n;
    const ll initial[6] = {
        0,
        2,
        24,
        96,
        416,
        1536
    };
    if (n <= 5) {
        cout << initial[n] << '\n';
        return 0;
    }
    Matrix T;
    T.a[0][0] = 6;
    T.a[0][1] = MOD - 8;
    T.a[0][2] = MOD - 8;
    T.a[0][3] = 16;
    T.a[1][0] = 1;
    T.a[2][1] = 1;
    T.a[3][2] = 1;
    Matrix P = power(T, n - 5);
    ll state[4] = {
        initial[5],
        initial[4],
        initial[3],
        initial[2]
    };
    ll ans = 0;
    for (int j = 0; j < 4; ++j) {
        ans = (ans + P.a[0][j] * state[j]) % MOD;
    }
    cout << ans << '\n';
}