#include <bits/stdc++.h>
using namespace std;
struct SPF {
    vector<int> spf;
    SPF(int n) : spf(n + 1) {
        iota(spf.begin(), spf.end(), 0);
        if (n >= 1) spf[1] = 1;
        for (int p = 2; 1LL * p * p <= n; ++p) {
            if (spf[p] != p) continue;
            for (long long x = 1LL * p * p; x <= n; x += p) {
                if (spf[x] == x) {
                    spf[x] = p;
                }
            }
        }
    }
    vector<pair<int,int>> factor(int x) const {
        vector<pair<int,int>> f;
        while (x > 1) {
            int p = spf[x];
            int cnt = 0;
            while (x % p == 0) {
                x /= p;
                ++cnt;
            }
            f.push_back({p, cnt});
        }
        return f;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int MAXV, q;
    cin >> MAXV >> q;
    SPF sieve(MAXV);
    while (q--) {
        int x;
        cin >> x;
        for (auto [p, e] : sieve.factor(x)) {
            cout << p << '^' << e << ' ';
        }
        cout << '\n';
    }
    return 0;
}