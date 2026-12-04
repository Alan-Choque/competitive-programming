#include <bits/stdc++.h>
using namespace std;
const int MOD = 998244353;
const int ROOT = 3;
int modPow(int a, int e) {
    long long r = 1;
    long long x = a;
    while (e) {
        if (e & 1) r = r * x % MOD;
        x = x * x % MOD;
        e >>= 1;
    }
    return (int)r;
}
void ntt(vector<int>& a, bool invert) {
    int n = (int)a.size();
    for (int i = 1, j = 0; i < n; ++i) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1)
            j ^= bit;
        j ^= bit;
        if (i < j)
            swap(a[i], a[j]);
    }
    for (int len = 2; len <= n; len <<= 1) {
        int wlen = modPow(
            ROOT,
            (MOD - 1) / len
        );
        if (invert)
            wlen = modPow(wlen, MOD - 2);
        for (int i = 0; i < n; i += len) {
            long long w = 1;
            int half = len >> 1;
            for (int j = 0; j < half; ++j) {
                int u = a[i + j];
                int v = (int)(a[i + j + half] * w % MOD);
                int x = u + v;
                if (x >= MOD) x -= MOD;
                int y = u - v;
                if (y < 0) y += MOD;
                a[i + j] = x;
                a[i + j + half] = y;
                w = w * wlen % MOD;
            }
        }
    }
    if (invert) {
        int invN = modPow(n, MOD - 2);
        for (int& x : a)
            x = (int)((long long)x * invN % MOD);
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    vector<int> pref;
    pref.reserve(s.size() + 1);
    pref.push_back(0);
    int sum = 0;
    for (char c : s) {
        sum += c - 'a' + 1;
        pref.push_back(sum);
    }
    int L = 1;
    while (L <= 2 * sum)
        L <<= 1;
    vector<int> a(L, 0);
    for (int x : pref)
        a[x] = 1;
    ntt(a, false);
    // Autocorrelation:
    // spectrum[d] = F[k] * F[-k].
    for (int k = 1; k < L / 2; ++k) {
        int other = L - k;
        int prod = (int)(
            (long long)a[k] * a[other] % MOD
        );
        a[k] = prod;
        a[other] = prod;
    }
    a[0] = (int)((long long)a[0] * a[0] % MOD);
    if (L > 1) {
        int k = L / 2;
        a[k] = (int)((long long)a[k] * a[k] % MOD);
    }
    ntt(a, true);
    int answer = 0;
    for (int d = 1; d <= sum; ++d) {
        if (a[d] != 0)
            ++answer;
    }
    cout << answer << '\n';
}