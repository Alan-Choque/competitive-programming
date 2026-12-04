#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
struct Line {
    ll A, B, C;
    bool operator==(const Line& o) const {
        return A == o.A && B == o.B && C == o.C;
    }
};
struct LineHash {
    size_t operator()(const Line& l) const {
        uint64_t h = 0x9e3779b97f4a7c15ULL;
        auto mix = [&](uint64_t x) {
            x += 0x9e3779b97f4a7c15ULL;
            x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
            x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
            x ^= x >> 31;
            h ^= x + 0x9e3779b97f4a7c15ULL +
                 (h << 6) + (h >> 2);
        };
        mix((uint64_t)l.A);
        mix((uint64_t)l.B);
        mix((uint64_t)l.C);
        return (size_t)h;
    }
};
bool makeLine(
    ll x1, ll y1,
    ll x2, ll y2,
    Line& out
) {
    if (x1 == x2 && y1 == y2) return false;
    ll A = y1 - y2;
    ll B = x2 - x1;
    ll C = x1 * y2 - x2 * y1;
    ll g = std::gcd(
        std::gcd(llabs(A), llabs(B)),
        llabs(C)
    );
    if (g != 0) {
        A /= g;
        B /= g;
        C /= g;
    }
    if (
        A < 0 ||
        (A == 0 && B < 0) ||
        (A == 0 && B == 0 && C < 0)
    ) {
        A = -A;
        B = -B;
        C = -C;
    }
    out = {A, B, C};
    return true;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    map<ll,int> freqMap;
    for (int i = 0; i < N; ++i) {
        ll x;
        cin >> x;
        ++freqMap[x];
    }
    int M = N / 2;
    vector<ll> value;
    vector<int> cnt;
    for (auto [x, c] : freqMap) {
        value.push_back(x);
        cnt.push_back(c);
    }
    int U = (int)value.size();
    // Every point must be (v,v).
    if (U == 1) {
        cout << 1 << '\n';
        return 0;
    }
    // Special case: exactly two values, each used N/2 times.
    // Anti-diagonal: k*(a,b) + (M-k)*(b,a), k=0..M.
    // Main diagonal exists additionally iff M is even.
    if (
        U == 2 &&
        cnt[0] == M &&
        cnt[1] == M
    ) {
        ll ans = M + 1;
        if (M % 2 == 0) {
            ++ans;
        }
        cout << ans % MOD << '\n';
        return 0;
    }
    unordered_map<ll,int> id;
    id.reserve(U * 2);
    for (int i = 0; i < U; ++i) {
        id[value[i]] = i;
    }
    ll answer = 0;
    // Horizontal and vertical lines.
    for (int i = 0; i < U; ++i) {
        if (cnt[i] >= M) {
            answer += 2;
        }
    }
    answer %= MOD;
    ll v1 = value[0];
    ll v2 = value[1];
    unordered_set<Line, LineHash> candidates;
    candidates.reserve((size_t)8 * U * U + 100);
    candidates.max_load_factor(0.7);
    auto addCandidate = [&](
        ll x1, ll y1,
        ll x2, ll y2
    ) {
        Line line;
        if (!makeLine(x1, y1, x2, y2, line)) {
            return;
        }
        // Horizontal / vertical lines were counted separately.
        if (line.A == 0 || line.B == 0) {
            return;
        }
        candidates.insert(line);
    };
    for (ll a : value) {
        for (ll b : value) {
            // v1 and v2 in different points.
            addCandidate(v1, a, v2, b);
            addCandidate(v1, a, b, v2);
            addCandidate(a, v1, v2, b);
            addCandidate(a, v1, b, v2);
            // v1 and v2 in the same point.
            addCandidate(v1, v2, a, b);
            addCandidate(v2, v1, a, b);
        }
    }
    auto countLine = [&](const Line& line) -> ll {
        vector<int> out(U, -1);
        vector<int> pred(U, -1);
        for (int i = 0; i < U; ++i) {
            // A*x + B*y + C = 0
            ll numerator =
                -line.A * value[i] -
                line.C;
            if (numerator % line.B != 0) {
                continue;
            }
            ll y = numerator / line.B;
            auto it = id.find(y);
            if (it == id.end()) {
                continue;
            }
            int j = it->second;
            out[i] = j;
            if (pred[j] != -1 && pred[j] != i) {
                return 0;
            }
            pred[j] = i;
        }
        vector<char> used(U, 0);
        ll ways = 1;
        // Fixed points (loops).
        for (int i = 0; i < U; ++i) {
            if (out[i] == i) {
                if (cnt[i] % 2 != 0) {
                    return 0;
                }
                used[i] = 1;
            }
        }
        // Paths start at vertices with no incoming edge.
        for (int s = 0; s < U; ++s) {
            if (used[s] || pred[s] != -1) {
                continue;
            }
            int cur = s;
            ll incoming = 0;
            while (true) {
                if (used[cur]) {
                    return 0;
                }
                used[cur] = 1;
                if (out[cur] == -1) {
                    if (incoming != cnt[cur]) {
                        return 0;
                    }
                    break;
                }
                ll outgoing =
                    (ll)cnt[cur] -
                    incoming;
                if (outgoing < 0) {
                    return 0;
                }
                incoming = outgoing;
                cur = out[cur];
            }
        }
        // Remaining components are cycles.
        for (int s = 0; s < U; ++s) {
            if (used[s]) continue;
            vector<int> cyc;
            int cur = s;
            while (!used[cur]) {
                used[cur] = 1;
                cyc.push_back(cur);
                if (out[cur] == -1) {
                    return 0;
                }
                cur = out[cur];
            }
            if (cur != s) {
                return 0;
            }
            if ((int)cyc.size() == 2) {
                int a = cyc[0];
                int b = cyc[1];
                if (
                    out[a] != b ||
                    out[b] != a ||
                    cnt[a] != cnt[b]
                ) {
                    return 0;
                }
                ways =
                    ways *
                    (cnt[a] + 1LL) %
                    MOD;
            } else {
                // For an affine map, nontrivial cycles can only have
                // length 2 (slope -1). Length 1 was handled above.
                return 0;
            }
        }
        return ways;
    };
    for (const Line& line : candidates) {
        answer += countLine(line);
        if (answer >= MOD) {
            answer -= MOD;
        }
    }
    cout << answer % MOD << '\n';
}