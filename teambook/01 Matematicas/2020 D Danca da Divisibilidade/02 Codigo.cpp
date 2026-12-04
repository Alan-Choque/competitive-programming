#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
struct Mat {
    ll a[2][2]{};
};
Mat mul(const Mat& A, const Mat& B) {
    Mat C;
    for (int i = 0; i < 2; ++i)
        for (int k = 0; k < 2; ++k)
            for (int j = 0; j < 2; ++j)
                C.a[i][j] = (C.a[i][j] + A.a[i][k] * B.a[k][j]) % MOD;
    return C;
}
Mat mpow(Mat A, long long e) {
    Mat R;
    R.a[0][0] = R.a[1][1] = 1;
    while (e) {
        if (e & 1) R = mul(R, A);
        A = mul(A, A);
        e >>= 1;
    }
    return R;
}
vector<int> prefix_function(const vector<ll>& s) {
    int n = (int)s.size();
    vector<int> pi(n);
    for (int i = 1; i < n; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) j = pi[j - 1];
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }
    return pi;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll m, k;
    cin >> n >> m >> k;
    vector<ll> A(n), B(n);
    for (auto &x : A) { cin >> x; x %= m; }
    for (auto &x : B) { cin >> x; x %= m; }
    vector<ll> da(n), target(n);
    auto norm = [&](ll x) {
        x %= m;
        if (x < 0) x += m;
        return x;
    };
    for (int i = 0; i < n; ++i) {
        da[i] = norm(A[(i + 1) % n] - A[i]);
        ll db = norm(B[(i + 1) % n] - B[i]);
        target[i] = norm(-db);
    }
    vector<ll> seq;
    seq.reserve(n + 1 + 2 * n - 1);
    for (ll x : target) seq.push_back(x);
    seq.push_back(m); // separator not in [0,m-1]
    for (int i = 0; i < 2 * n - 1; ++i) seq.push_back(da[i % n]);
    auto pi = prefix_function(seq);
    int good = 0;
    bool zeroGood = false;
    int offset = n + 1;
    for (int idx = offset; idx < (int)seq.size(); ++idx) {
        if (pi[idx] == n) {
            int start = idx - n + 1 - offset;
            if (0 <= start && start < n) {
                ++good;
                if (start == 0) zeroGood = true;
            }
        }
    }
    Mat T;
    T.a[0][0] = 0;
    T.a[0][1] = (n - 1) % MOD;
    T.a[1][0] = 1;
    T.a[1][1] = (n - 2) % MOD;
    Mat R = mpow(T, k);
    ll f0 = R.a[0][0];
    ll f1 = R.a[1][0];
    ll ans = 0;
    if (zeroGood) ans = (ans + f0) % MOD;
    int other = good - (zeroGood ? 1 : 0);
    ans = (ans + (ll)other * f1) % MOD;
    cout << ans << '\n';
}