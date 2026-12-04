#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int parseMask(const string& s) {
    int mask = 0;
    for (char c : s)
        mask = (mask << 1) | (c - '0');
    return mask;
}
ll choose3(ll n) {
    if (n < 3) return 0;
    return n * (n - 1) * (n - 2) / 6;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    cin >> N >> K;
    int U = 1 << K;
    vector<ll> f(U, 0);
    for (int i = 0; i < N; ++i) {
        string s;
        cin >> s;
        ++f[parseMask(s)];
    }
    for (int b = 0; b < K; ++b)
        for (int mask = 0; mask < U; ++mask)
            if (mask & (1 << b))
                f[mask] += f[mask ^ (1 << b)];
    for (int mask = 0; mask < U; ++mask)
        f[mask] = choose3(f[mask]);
    for (int b = 0; b < K; ++b)
        for (int mask = 0; mask < U; ++mask)
            if (mask & (1 << b))
                f[mask] -= f[mask ^ (1 << b)];
    int M; cin >> M;
    while (M--) {
        string s;
        cin >> s;
        cout << f[parseMask(s)] << '\n';
    }
}