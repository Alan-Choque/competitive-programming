#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Signature {
    array<unsigned long long, 8> bits{};
    bool operator==(const Signature& other) const {
        return bits == other.bits;
    }
};
struct SignatureHash {
    size_t operator()(const Signature& s) const {
        uint64_t h = 0x9e3779b97f4a7c15ULL;
        for (uint64_t x : s.bits) {
            x += 0x9e3779b97f4a7c15ULL;
            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
            x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
            x ^= x >> 31;
            h ^= x + 0x9e3779b97f4a7c15ULL +
                 (h << 6) + (h >> 2);
        }
        return (size_t)h;
    }
};
struct Plane {
    ll A, B, C, D;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int M, N;
    cin >> M >> N;
    vector<Plane> planes(M);
    for (auto& p : planes) {
        cin >> p.A >> p.B >> p.C >> p.D;
    }
    unordered_map<Signature, int, SignatureHash> cnt;
    cnt.reserve(N * 2);
    cnt.max_load_factor(0.7);
    int answer = 0;
    for (int i = 0; i < N; ++i) {
        ll x, y, z;
        cin >> x >> y >> z;
        Signature sig;
        for (int j = 0; j < M; ++j) {
            const auto& p = planes[j];
            ll value =
                p.A * x +
                p.B * y +
                p.C * z -
                p.D;
            if (value > 0) {
                sig.bits[j >> 6] |=
                    1ULL << (j & 63);
            }
        }
        int current = ++cnt[sig];
        answer = max(answer, current);
    }
    cout << answer << '\n';
}