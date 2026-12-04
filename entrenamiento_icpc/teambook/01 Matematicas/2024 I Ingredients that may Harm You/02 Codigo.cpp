#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MAXV = 1000000;
const ll MOD = 1000000007LL;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    vector<int> freq(MAXV + 1, 0);
    for (int i = 0; i < n; ++i) {
        int x; cin >> x;
        freq[x]++;
    }
    vector<int> cnt(MAXV + 1, 0);
    for (int d = 1; d <= MAXV; ++d) {
        for (int m = d; m <= MAXV; m += d) {
            cnt[d] += freq[m];
        }
    }
    vector<int> spf(MAXV + 1);
    for (int i = 0; i <= MAXV; ++i) spf[i] = i;
    for (int i = 2; 1LL * i * i <= MAXV; ++i) {
        if (spf[i] != i) continue;
        for (int j = i * i; j <= MAXV; j += i) {
            if (spf[j] == j) spf[j] = i;
        }
    }
    vector<ll> pow2(n + 1, 1);
    for (int i = 1; i <= n; ++i) {
        pow2[i] = pow2[i - 1] * 2 % MOD;
    }
    int q; cin >> q;
    while (q--) {
        int x;
        cin >> x;
        vector<int> primes;
        int y = x;
        while (y > 1) {
            int p = spf[y];
            primes.push_back(p);
            while (y % p == 0) y /= p;
        }
        int bad = 0;
        int k = (int)primes.size();
        for (int mask = 1; mask < (1 << k); ++mask) {
            int prod = 1;
            int bits = 0;
            for (int i = 0; i < k; ++i) {
                if (mask >> i & 1) {
                    prod *= primes[i];
                    bits++;
                }
            }
            if (bits & 1) bad += cnt[prod];
            else bad -= cnt[prod];
        }
        int good = n - bad;
        cout << pow2[good] << '\n';
    }
    return 0;
}