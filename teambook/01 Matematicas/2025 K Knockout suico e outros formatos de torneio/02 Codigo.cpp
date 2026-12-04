#include <bits/stdc++.h>
using namespace std;
using int64 = long long;
const int64 MOD = 1000000007LL;
static int64 modpow(int64 a, int64 e) {
    int64 r = 1;
    while (e) {
        if (e & 1) r = (__int128)r * a % MOD;
        a = (__int128)a * a % MOD;
        e >>= 1;
    }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int64 A, B;
    cin >> A >> B;
    const int LIM = 130;
    int64 need = 0;
    int64 ca = min<int64>(A, LIM);
    int64 cb = min<int64>(B, LIM);
    for (int64 da = 1; da <= ca; ++da) {
        int64 i = A - da;
        for (int64 db = 1; db <= cb; ++db) {
            int64 j = B - db;
            int v2 = __builtin_popcountll((unsigned long long)i)
                   + __builtin_popcountll((unsigned long long)j)
                   - __builtin_popcountll((unsigned long long)(i + j));
            int64 req = i + j - v2 + 1;
            need = max(need, req);
        }
    }
    cout << modpow(2, need) << '\n';
}