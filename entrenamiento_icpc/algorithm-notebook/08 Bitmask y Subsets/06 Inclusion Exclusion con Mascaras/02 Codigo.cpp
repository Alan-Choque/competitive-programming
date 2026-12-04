#include <bits/stdc++.h>
using namespace std;
// Cuenta numeros <= N divisibles por al menos uno
// de K valores (asumidos apropiados para inclusion-exclusion).
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long N;
    int k;
    cin >> N >> k;
    vector<long long> p(k);
    for (auto &x : p) cin >> x;
    long long answer = 0;
    for (int mask = 1; mask < (1 << k); ++mask) {
        __int128 l = 1;
        bool overflow = false;
        for (int i = 0; i < k; ++i) {
            if (!(mask >> i & 1)) continue;
            long long g = std::gcd((long long)l, p[i]);
            l = l / g * p[i];
            if (l > N) {
                overflow = true;
                break;
            }
        }
        if (overflow) continue;
        long long ways = N / (long long)l;
        if (__builtin_popcount((unsigned)mask) & 1) {
            answer += ways;
        } else {
            answer -= ways;
        }
    }
    cout << answer << '\n';
    return 0;
}