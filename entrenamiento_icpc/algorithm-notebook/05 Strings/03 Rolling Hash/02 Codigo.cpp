#include <bits/stdc++.h>
using namespace std;
struct DoubleHash {
    static const int M1 = 1000000007;
    static const int M2 = 1000000009;
    static const int BASE = 911382323;
    vector<int> h1, h2, p1, p2;
    DoubleHash(const string& s) {
        int n = (int)s.size();
        h1.assign(n + 1, 0);
        h2.assign(n + 1, 0);
        p1.assign(n + 1, 1);
        p2.assign(n + 1, 1);
        for (int i = 0; i < n; ++i) {
            int x = (unsigned char)s[i] + 1;
            h1[i + 1] = ((long long)h1[i] * BASE + x) % M1;
            h2[i + 1] = ((long long)h2[i] * BASE + x) % M2;
            p1[i + 1] = (long long)p1[i] * BASE % M1;
            p2[i + 1] = (long long)p2[i] * BASE % M2;
        }
    }
    pair<int,int> get(int l, int r) const {
        long long x1 =
            h1[r] - (long long)h1[l] * p1[r - l] % M1;
        long long x2 =
            h2[r] - (long long)h2[l] * p2[r - l] % M2;
        if (x1 < 0) x1 += M1;
        if (x2 < 0) x2 += M2;
        return {(int)x1, (int)x2};
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    int q;
    cin >> s >> q;
    DoubleHash h(s);
    while (q--) {
        int l1, r1, l2, r2;
        cin >> l1 >> r1 >> l2 >> r2;
        --l1; --l2;
        // Entrada usa intervalos inclusivos.
        ++r1;
        ++r2;
        bool sameLength = (r1 - l1 == r2 - l2);
        bool equal = sameLength && (h.get(l1, r1) == h.get(l2, r2));
        cout << (equal ? "YES\n" : "NO\n");
    }
    return 0;
}