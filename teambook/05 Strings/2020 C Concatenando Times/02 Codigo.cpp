#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const int MOD1 = 1000000007;
const int MOD2 = 1000000009;
const int BASE = 911382323;
struct Key {
    int h1, h2, len;
    bool operator==(const Key& o) const {
        return h1 == o.h1 && h2 == o.h2 && len == o.len;
    }
};
struct KeyHash {
    size_t operator()(const Key& k) const {
        uint64_t x = (uint32_t)k.h1;
        x = x * 1000003ULL + (uint32_t)k.h2;
        x = x * 1000003ULL + (uint32_t)k.len;
        x ^= x >> 23;
        x *= 0x2127599bf4325c37ULL;
        x ^= x >> 47;
        return (size_t)x;
    }
};
struct WordHash {
    vector<int> h1, h2;
    WordHash() = default;
    WordHash(const string& s) {
        int n = (int)s.size();
        h1.assign(n + 1, 0);
        h2.assign(n + 1, 0);
        for (int i = 0; i < n; ++i) {
            int v = s[i] - 'a' + 1;
            h1[i + 1] = ((ll)h1[i] * BASE + v) % MOD1;
            h2[i + 1] = ((ll)h2[i] * BASE + v) % MOD2;
        }
    }
};
vector<int> pw1, pw2;
Key subKey(const WordHash& w, int l, int r) {
    ll x1 = w.h1[r] - (ll)w.h1[l] * pw1[r - l] % MOD1;
    ll x2 = w.h2[r] - (ll)w.h2[l] * pw2[r - l] % MOD2;
    if (x1 < 0) x1 += MOD1;
    if (x2 < 0) x2 += MOD2;
    return {(int)x1, (int)x2, r - l};
}
struct Group {
    vector<pair<int,int>> A;
    vector<pair<int,int>> B;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int M, N;
    cin >> M >> N;
    vector<string> A(M), B(N);
    int maxLen = 0;
    for (string& s : A) {
        cin >> s;
        maxLen = max(maxLen, (int)s.size());
    }
    for (string& s : B) {
        cin >> s;
        maxLen = max(maxLen, (int)s.size());
    }
    pw1.assign(maxLen + 1, 1);
    pw2.assign(maxLen + 1, 1);
    for (int i = 1; i <= maxLen; ++i) {
        pw1[i] = (ll)pw1[i - 1] * BASE % MOD1;
        pw2[i] = (ll)pw2[i - 1] * BASE % MOD2;
    }
    vector<WordHash> HA(M), HB(N);
    unordered_map<Key, int, KeyHash> fullA, fullB;
    fullA.reserve(M * 2 + 10);
    fullB.reserve(N * 2 + 10);
    for (int i = 0; i < M; ++i) {
        HA[i] = WordHash(A[i]);
        fullA[subKey(HA[i], 0, (int)A[i].size())] = i;
    }
    for (int i = 0; i < N; ++i) {
        HB[i] = WordHash(B[i]);
        fullB[subKey(HB[i], 0, (int)B[i].size())] = i;
    }
    unordered_map<Key, Group, KeyHash> groups;
    groups.reserve((size_t)max(16, 2 * (M + N)));
    // A: x = x' + S
    for (int i = 0; i < M; ++i) {
        int len = (int)A[i].size();
        for (int cut = 1; cut < len; ++cut) {
            Key prefix = subKey(HA[i], 0, cut);
            auto it = fullA.find(prefix);
            if (it == fullA.end()) continue;
            Key residual = subKey(HA[i], cut, len);
            groups[residual].A.push_back({i, it->second});
        }
    }
    // B: z' = S + z
    for (int i = 0; i < N; ++i) {
        int len = (int)B[i].size();
        for (int cut = 1; cut < len; ++cut) {
            Key suffix = subKey(HB[i], cut, len);
            auto it = fullB.find(suffix);
            if (it == fullB.end()) continue;
            Key residual = subKey(HB[i], 0, cut);
            groups[residual].B.push_back({it->second, i});
        }
    }
    vector<char> badA(M, 0), badB(N, 0);
    for (auto& [key, g] : groups) {
        if (g.A.empty() || g.B.empty()) continue;
        for (auto [x, xp] : g.A) {
            badA[x] = 1;
            badA[xp] = 1;
        }
        for (auto [z, zp] : g.B) {
            badB[z] = 1;
            badB[zp] = 1;
        }
    }
    int peculiarA = 0;
    int peculiarB = 0;
    for (char x : badA) peculiarA += !x;
    for (char x : badB) peculiarB += !x;
    cout << peculiarA << ' ' << peculiarB << '\n';
}