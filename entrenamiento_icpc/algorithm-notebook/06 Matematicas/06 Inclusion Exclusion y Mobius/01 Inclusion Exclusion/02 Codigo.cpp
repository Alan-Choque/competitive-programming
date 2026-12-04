#include <bits/stdc++.h>
using namespace std;
// Cuenta cuantos numeros en [1..N] son divisibles
// por al menos uno de los primos dados.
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
        __int128 prod = 1;
        int bits = 0;
        bool tooLarge = false;
        for (int i = 0; i < k; ++i) {
            if (!(mask >> i & 1)) continue;
            ++bits;
            prod *= p[i];
            if (prod > N) {
                tooLarge = true;
                break;
            }
        }
        if (tooLarge) continue;
        long long cnt = N / (long long)prod;
        if (bits & 1) answer += cnt;
        else answer -= cnt;
    }
    cout << answer << '\n';
    return 0;
}