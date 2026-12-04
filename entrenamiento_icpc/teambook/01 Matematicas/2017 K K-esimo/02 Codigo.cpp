#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Mat {
    ll a[2][2];
};
ll MOD;
Mat mul(const Mat& x, const Mat& y) {
    Mat r{};
    for (int i = 0; i < 2; i++)
        for (int k = 0; k < 2; k++)
            for (int j = 0; j < 2; j++)
                r.a[i][j] = (r.a[i][j] + x.a[i][k] * y.a[k][j]) % MOD;
    return r;
}
Mat mpow(Mat a, long long e) {
    Mat r{};
    r.a[0][0] = r.a[1][1] = 1;
    while (e) {
        if (e & 1) r = mul(r, a);
        a = mul(a, a);
        e >>= 1;
    }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll A, B, N;
    int K;
    cin >> A >> B >> N >> K;
    MOD = 1;
    for (int i = 0; i < K; i++) MOD *= 10;
    ll s;
    if (N == 0) {
        s = 2 % MOD;
    } else if (N == 1) {
        s = (2 * A) % MOD;
    } else {
        ll c = (B - A * A) % MOD;
        if (c < 0) c += MOD;
        Mat m{};
        m.a[0][0] = (2 * A) % MOD;
        m.a[0][1] = c;
        m.a[1][0] = 1;
        Mat p = mpow(m, N - 1);
        ll s1 = (2 * A) % MOD;
        ll s0 = 2 % MOD;
        s = (p.a[0][0] * s1 + p.a[0][1] * s0) % MOD;
    }
    ll a2 = A * A;
    bool subtractOne = false;
    if (a2 > B) {
        subtractOne = true;
    } else if (a2 < B && N % 2 == 0) {
        subtractOne = true;
    }
    if (subtractOne)
        s = (s - 1 + MOD) % MOD;
    ll div = 1;
    for (int i = 1; i < K; i++) div *= 10;
    cout << (s / div) % 10 << '\n';
}