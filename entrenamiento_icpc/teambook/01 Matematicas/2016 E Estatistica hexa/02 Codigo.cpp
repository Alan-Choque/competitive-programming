#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
using ll = long long;
const ll MOD = 1000000007LL;
int digit(char c) {
    if ('0' <= c && c <= '9') return c - '0';
    return c - 'a' + 10;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string ns;
    cin >> ns;
    int n = stoi(ns, nullptr, 16);
    vector<vector<int>> a(n);
    for (int i = 0; i < n; i++) {
        string s;
        cin >> s;
        for (char c : s) a[i].push_back(digit(c));
    }
    const int D = 16;
    const int SZ = 1 << D;
    vector<ull> sum(SZ);
    for (int mask = 0; mask < SZ; mask++) {
        ull cur = 0;
        for (auto &v : a) {
            ull x = 0;
            for (int d : v) {
                if (mask >> d & 1) continue;
                x = x * 16 + d;
            }
            cur += x;
        }
        sum[mask] = cur;
    }
    const ull INF = numeric_limits<ull>::max() / 4;
    vector<ull> mn(SZ, INF), mx(SZ, 0);
    mn[0] = 0;
    for (int mask = 0; mask < SZ; mask++) {
        for (int d = 0; d < D; d++) {
            if (mask >> d & 1) continue;
            int nxt = mask | (1 << d);
            mn[nxt] = min(mn[nxt], mn[mask] + sum[nxt]);
            mx[nxt] = max(mx[nxt], mx[mask] + sum[nxt]);
        }
    }
    ll fact[17];
    fact[0] = 1;
    for (int i = 1; i <= 16; i++)
        fact[i] = fact[i - 1] * i % MOD;
    ll total = 0;
    for (int mask = 1; mask < SZ; mask++) {
        int k = __builtin_popcount((unsigned)mask);
        ll ways = fact[k] * fact[16 - k] % MOD;
        total = (total + (sum[mask] % MOD) * ways) % MOD;
    }
    cout << hex << nouppercase
         << mn[SZ - 1] << ' '
         << mx[SZ - 1] << ' '
         << total << '\n';
}