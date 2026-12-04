#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    cin >> N >> Q;
    vector<ll> A(N + 1);
    for (int i = 1; i <= N; ++i) cin >> A[i];
    const int MAXV = 100000;
    vector<int> spf(MAXV + 1);
    iota(spf.begin(), spf.end(), 0);
    for (int p = 2; p * p <= MAXV; ++p) {
        if (spf[p] != p) continue;
        for (int x = p * p; x <= MAXV; x += p)
            if (spf[x] == x) spf[x] = p;
    }
    auto primes = [&](int x) {
        vector<int> ps;
        while (x > 1) {
            int p = spf[x];
            ps.push_back(p);
            while (x % p == 0) x /= p;
        }
        return ps;
    };
    vector<vector<int>> terms(N + 1);
    for (int i = 2; i <= N; ++i) {
        auto ps = primes(i);
        int k = (int)ps.size();
        terms[i].reserve((1 << k) - 1);
        for (int mask = 1; mask < (1 << k); ++mask) {
            int prod = 1;
            for (int j = 0; j < k; ++j)
                if (mask >> j & 1) prod *= ps[j];
            terms[i].push_back(prod);
        }
    }
    vector<vector<pair<int,ll>>> updates(Q + 1);
    for (int q = 1; q <= Q; ++q) {
        int c;
        ll d;
        cin >> c >> d;
        auto ps = primes(c);
        int k = (int)ps.size();
        updates[q].reserve((1 << k) - 1);
        for (int mask = 1; mask < (1 << k); ++mask) {
            int prod = 1;
            for (int j = 0; j < k; ++j)
                if (mask >> j & 1) prod *= ps[j];
            ll val = (__builtin_popcount((unsigned)mask) & 1) ? d : -d;
            updates[q].push_back({prod, val});
        }
    }
    vector<int> lo(N + 1, 1), hi(N + 1, Q + 1);
    vector<vector<int>> bucket(Q + 1);
    vector<ll> add(MAXV + 1);
    bool changed = true;
    while (changed) {
        changed = false;
        for (int q = 1; q <= Q; ++q) bucket[q].clear();
        for (int i = 1; i <= N; ++i) {
            if (lo[i] < hi[i]) {
                changed = true;
                int mid = (lo[i] + hi[i]) / 2;
                if (mid <= Q) bucket[mid].push_back(i);
            }
        }
        if (!changed) break;
        fill(add.begin(), add.end(), 0);
        for (int q = 1; q <= Q; ++q) {
            for (auto [s, v] : updates[q]) add[s] += v;
            for (int i : bucket[q]) {
                ll moved = 0;
                for (int s : terms[i]) moved += add[s];
                if (moved >= A[i]) hi[i] = q;
                else lo[i] = q + 1;
            }
        }
    }
    for (int i = 1; i <= N; ++i) {
        if (lo[i] == Q + 1) cout << -1 << '\n';
        else cout << lo[i] << '\n';
    }
}