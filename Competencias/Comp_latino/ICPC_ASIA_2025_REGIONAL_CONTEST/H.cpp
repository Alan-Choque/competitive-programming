#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int k;
    long long t;
    if (!(cin >> k >> t)) return 0;
    string d;
    cin >> d;

    int n = 1 << k;
    vector<int> pi(n);
    for (int i = 1; i < n; ++i) {
        int j = pi[i - 1];
        while (j > 0 && d[i] != d[j]) j = pi[j - 1];
        if (d[i] == d[j]) ++j;
        pi[i] = j;
    }
    int p = n - pi[n - 1];
    if (n % p != 0) p = n;
    bool igual = true;
    for (int i = 1; i < n; ++i) {
        if (d[i] != d[0]) { igual = false; break; }
    }
    if (igual) {
        cout << string(n, d[0]) << '\n';
        return 0;
    }

    int r = (k == 0 ? 0 : (int)(t % k));
    if (r == 0) {
        string s = d;
        s += d;
        int i = 0, j = 1, len = 0;
        while (i < n && j < n && len < n) {
            char a = s[i + len], b = s[j + len];
            if (a == b) {
                ++len;
            } else if (a > b) {
                i = i + len + 1;
                if (i <= j) i = j + 1;
                len = 0;
            } else {
                j = j + len + 1;
                if (j <= i) j = i + 1;
                len = 0;
            }
        }
        int start = min(i, j);
        cout << s.substr(start, n) << '\n';
        return 0;
    }
    vector<int> c(n);
    int mask = n - 1;
    for (int pos = 0; pos < n; ++pos) {
        int x = pos;
        int val = ((x >> r) | (x << (k - r))) & mask;
        c[pos] = val;
    }
    auto less_m = [&](int m1, int m2) -> bool {
        if (m1 == m2) return false;
        for (int pos = 0; pos < n; ++pos) {
            char a = d[(m1 + c[pos]) & mask];
            char b = d[(m2 + c[pos]) & mask];
            if (a < b) return true;
            if (a > b) return false;
        }
        return false;
    };

    int best_m = 0;
    for (int m = 1; m < p; ++m) {
        if (less_m(m, best_m)) best_m = m;
    }

    string ans(n, 'a');
    for (int pos = 0; pos < n; ++pos) {
        int idx = (best_m + c[pos]) & mask;
        ans[pos] = d[idx];
    }
    cout << ans << '\n';

    return 0;
}
