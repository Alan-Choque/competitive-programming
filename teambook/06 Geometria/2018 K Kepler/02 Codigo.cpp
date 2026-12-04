#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
using ld = long double;
const ld PI = acosl(-1.0L);
const ld TWO_PI = 2.0L * PI;
const ld PERT = 5e-15L;
const ld ANG_EPS = 1e-18L;
struct Circle {
    ll x, y, r; // scaled by 1000
    ld xp, yp, rp; // original units, radius symbolically perturbed
};
struct Event {
    ld t;
    int a, b;
    int gen;
    bool operator<(const Event& o) const {
        if (t != o.t) return t > o.t;
        if (a != o.a) return a > o.a;
        return b > o.b;
    }
};
static inline uint64_t pairKey(int a, int b) {
    if (a > b) swap(a, b);
    return (uint64_t)(uint32_t)a << 32 |
           (uint32_t)b;
}
ll parseScaled(const string& s) {
    int sign = 1;
    int p = 0;
    if (s[p] == '-') {
        sign = -1;
        ++p;
    }
    ll whole = 0;
    while (p < (int)s.size() && s[p] != '.') {
        whole = whole * 10 + (s[p] - '0');
        ++p;
    }
    ll frac = 0;
    int digits = 0;
    if (p < (int)s.size() && s[p] == '.') {
        ++p;
        while (p < (int)s.size() && digits < 3) {
            frac = frac * 10 + (s[p] - '0');
            ++p;
            ++digits;
        }
    }
    while (digits < 3) {
        frac *= 10;
        ++digits;
    }
    return sign * (whole * 1000 + frac);
}
ld normalizeAngle(ld a) {
    a = fmodl(a, TWO_PI);
    if (a < 0) a += TWO_PI;
    return a;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<Circle> c(N);
    for (int i = 0; i < N; ++i) {
        string sx, sy, sr;
        cin >> sx >> sy >> sr;
        c[i].x = parseScaled(sx);
        c[i].y = parseScaled(sy);
        c[i].r = parseScaled(sr);
        c[i].xp = (ld)c[i].x / 1000.0L;
        c[i].yp = (ld)c[i].y / 1000.0L;
        c[i].rp =
            (ld)c[i].r / 1000.0L +
            PERT * (ld)i;
    }
    auto intersectsExact = [&](int i, int j) -> bool {
        ll dx = c[i].x - c[j].x;
        ll dy = c[i].y - c[j].y;
        ll dr = c[i].r - c[j].r;
        i128 d2 =
            (i128)dx * dx +
            (i128)dy * dy;
        i128 r2 =
            (i128)dr * dr;
        return r2 < d2;
    };
    // Choose a fixed generic initial angle.
    // Symbolic radius perturbation makes accidental ties practically
    // impossible without altering which pairs intersect.
    const ld theta0 = 0.314159265358979323846L;
    vector<int> order(N);
    iota(order.begin(), order.end(), 0);
    auto supportAtStart = [&](int i) -> ld {
        return
            c[i].rp +
            c[i].xp * cosl(theta0) +
            c[i].yp * sinl(theta0);
    };
    sort(order.begin(), order.end(), [&](int a, int b) {
        ld fa = supportAtStart(a);
        ld fb = supportAtStart(b);
        if (fa != fb) return fa < fb;
        return a < b;
    });
    vector<int> prv(N, -1), nxt(N, -1);
    for (int p = 0; p < N; ++p) {
        int id = order[p];
        if (p > 0) prv[id] = order[p - 1];
        if (p + 1 < N) nxt[id] = order[p + 1];
    }
    priority_queue<Event> pq;
    unordered_map<uint64_t, int> generation;
    generation.reserve((size_t)8 * N + 100);
    generation.max_load_factor(0.7);
    auto eventPhases = [&](int i, int j) -> array<ld,2> {
        ld A = c[i].xp - c[j].xp;
        ld B = c[i].yp - c[j].yp;
        ld C = c[i].rp - c[j].rp;
        ld D = hypotl(A, B);
        ld q = -C / D;
        if (q > 1) q = 1;
        if (q < -1) q = -1;
        ld phi = atan2l(B, A);
        ld alpha = acosl(q);
        ld a1 = normalizeAngle(phi - alpha);
        ld a2 = normalizeAngle(phi + alpha);
        ld p1 = normalizeAngle(a1 - theta0);
        ld p2 = normalizeAngle(a2 - theta0);
        if (p1 > p2) swap(p1, p2);
        return {p1, p2};
    };
    auto schedule = [&](int a, int b, ld current) {
        if (a == -1 || b == -1) return;
        if (!intersectsExact(a, b)) return;
        auto phases = eventPhases(a, b);
        ld chosen = -1;
        if (phases[0] > current + ANG_EPS) {
            chosen = phases[0];
        } else if (phases[1] > current + ANG_EPS) {
            chosen = phases[1];
        } else {
            return;
        }
        uint64_t key = pairKey(a, b);
        int gen = ++generation[key];
        pq.push({chosen, a, b, gen});
    };
    for (int i = 0; i + 1 < N; ++i) {
        schedule(order[i], order[i + 1], -1.0L);
    }
    long long crossings = 0;
    ld current = -1.0L;
    while (!pq.empty()) {
        Event e = pq.top();
        pq.pop();
        uint64_t key = pairKey(e.a, e.b);
        auto itGen = generation.find(key);
        if (itGen == generation.end() ||
            itGen->second != e.gen) {
            continue;
        }
        int a = e.a;
        int b = e.b;
        // Must still be adjacent.
        bool aBeforeB = (nxt[a] == b);
        bool bBeforeA = (nxt[b] == a);
        if (!aBeforeB && !bBeforeA) {
            continue;
        }
        current = e.t;
        // Put them in actual left-to-right order before swapping.
        int L = aBeforeB ? a : b;
        int R = aBeforeB ? b : a;
        int p = prv[L];
        int q = nxt[R];
        // p - L - R - q  ->  p - R - L - q
        if (p != -1) nxt[p] = R;
        prv[R] = p;
        nxt[R] = L;
        prv[L] = R;
        nxt[L] = q;
        if (q != -1) prv[q] = L;
        ++crossings;
        if (crossings > 2LL * N) {
            cout << "greater\n";
            return 0;
        }
        // The three new adjacencies.
        schedule(p, R, current);
        schedule(R, L, current);
        schedule(L, q, current);
    }
    cout << crossings << '\n';
}