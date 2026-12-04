#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) {
        if (e & 1) r = r * a % MOD;
        a = a * a % MOD;
        e >>= 1;
    }
    return r;
}
ll count_leq(ll A, ll B, ll C) {
    if (A < 0 || B < 0 || C < 0) return 0;
    ll dp[2][2][2] = {};
    dp[1][1][1] = 1;
    for (int bit = 30; bit >= 0; --bit) {
        ll ndp[2][2][2] = {};
        int la = (A >> bit) & 1;
        int lb = (B >> bit) & 1;
        int lc = (C >> bit) & 1;
        for (int ta = 0; ta < 2; ++ta)
            for (int tb = 0; tb < 2; ++tb)
                for (int tc = 0; tc < 2; ++tc) {
                    ll cur = dp[ta][tb][tc];
                    if (!cur) continue;
                    for (int xa = 0; xa < 2; ++xa) {
                        if (ta && xa > la) continue;
                        for (int xb = 0; xb < 2; ++xb) {
                            if (tb && xb > lb) continue;
                            int xc = xa ^ xb;
                            if (tc && xc > lc) continue;
                            int nta = ta && (xa == la);
                            int ntb = tb && (xb == lb);
                            int ntc = tc && (xc == lc);
                            ndp[nta][ntb][ntc] += cur;
                            if (ndp[nta][ntb][ntc] >= MOD)
                                ndp[nta][ntb][ntc] -= MOD;
                        }
                    }
                }
        memcpy(dp, ndp, sizeof(dp));
    }
    ll ans = 0;
    for (int a = 0; a < 2; ++a)
        for (int b = 0; b < 2; ++b)
            for (int c = 0; c < 2; ++c)
                ans = (ans + dp[a][b][c]) % MOD;
    return ans;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll L[3], R[3];
    cin >> L[0] >> R[0] >> L[1] >> R[1] >> L[2] >> R[2];
    ll lose = 0;
    for (int mask = 0; mask < 8; ++mask) {
        ll X = (mask & 1) ? L[0] - 1 : R[0];
        ll Y = (mask & 2) ? L[1] - 1 : R[1];
        ll Z = (mask & 4) ? L[2] - 1 : R[2];
        ll ways = count_leq(X, Y, Z);
        if (__builtin_popcount((unsigned)mask) & 1)
            lose = (lose - ways + MOD) % MOD;
        else
            lose = (lose + ways) % MOD;
    }
    ll total = 1;
    for (int i = 0; i < 3; ++i)
        total = total * ((R[i] - L[i] + 1) % MOD) % MOD;
    ll win = (total - lose + MOD) % MOD;
    cout << win * modpow(total, MOD - 2) % MOD << '\n';
}