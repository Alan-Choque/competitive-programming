#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll INF = (1LL << 62);
struct Point {
    ll x, y;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    vector<Point> p(n);
    for (auto &q : p) cin >> q.x >> q.y;
    Point anchor[2];
    cin >> anchor[0].x >> anchor[0].y
        >> anchor[1].x >> anchor[1].y;
    auto moved = [&](int i, int f) -> Point {
        return {p[i].x + anchor[f].x,
                p[i].y + anchor[f].y};
    };
    auto orientation = [&](Point a, Point b, Point c) -> int {
        __int128 v =
            (__int128)(b.y - a.y) * (c.x - b.x) -
            (__int128)(b.x - a.x) * (c.y - b.y);
        if (v == 0) return 0;
        return v > 0 ? 2 : 1;
    };
    auto isConvex = [&](int a, int b, int c,
                        int fa, int fb, int fc) -> int {
        if (a < 0 || b < 0 || c < 0) return 0;
        return orientation(moved(a, fa), moved(b, fb), moved(c, fc));
    };
    auto triangleArea2 = [&](Point a, Point b, Point c) -> ll {
        __int128 v =
            (__int128)a.x * (b.y - c.y) +
            (__int128)b.x * (c.y - a.y) +
            (__int128)c.x * (a.y - b.y);
        if (v < 0) v = -v;
        return (ll)v;
    };
    auto addArea = [&](int firstChoice,
                       int a, int b,
                       int fa, int fb) -> ll {
        if (a < 0 || b < 0) return 0;
        return triangleArea2(
            moved(0, firstChoice),
            moved(a, fa),
            moved(b, fb)
        );
    };
    auto solve = [&](int flag) -> ll {
        array<ll, 16> dp, next;
        dp.fill(INF);
        for (int first = 0; first < 2; ++first) {
            for (int second = 0; second < 2; ++second) {
                int state =
                    (first << 3) |
                    (second << 2) |
                    (second << 1) |
                    first;
                dp[state] = 0;
            }
        }
        for (int at = 2; at < n; ++at) {
            next.fill(INF);
            for (int state = 0; state < 16; ++state) {
                if (dp[state] == INF) continue;
                int first = (state >> 3) & 1;
                int second = (state >> 2) & 1;
                int prev = (state >> 1) & 1;
                int prevprev = state & 1;
                for (int cur = 0; cur < 2; ++cur) {
                    int local = isConvex(
                        at, at - 1, at - 2,
                        cur, prev, prevprev
                    );
                    int fan = isConvex(
                        1, 0, at,
                        second, first, cur
                    );
                    bool ok = false;
                    if (local == 0 && at == 2) {
                        ok = true;
                    } else if (local == flag && fan == flag) {
                        ok = true;
                    }
                    if (!ok) continue;
                    int ns =
                        (first << 3) |
                        (second << 2) |
                        (cur << 1) |
                        prev;
                    ll cost = addArea(
                        first,
                        at - 1, at,
                        prev, cur
                    );
                    next[ns] = min(next[ns], dp[state] + cost);
                }
            }
            dp = next;
        }
        ll ans = INF;
        for (int state = 0; state < 16; ++state) {
            if (dp[state] == INF) continue;
            int first = (state >> 3) & 1;
            int second = (state >> 2) & 1;
            int last = (state >> 1) & 1;
            if (isConvex(1, 0, n - 1,
                         second, first, last) == flag) {
                ans = min(ans, dp[state]);
            }
        }
        return ans;
    };
    ll ans = min(solve(1), solve(2));
    cout << fixed << setprecision(3)
         << (long double)ans / 8.0L << '\n';
}