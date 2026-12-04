#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
const i128 INF128 = (i128(1) << 120);
struct Point {
    ll x, y;
    bool operator<(const Point& o) const {
        if (x != o.x) return x < o.x;
        return y < o.y;
    }
};
i128 dist2(const Point& a, const Point& b) {
    i128 dx = (i128)a.x - b.x;
    i128 dy = (i128)a.y - b.y;
    return dx * dx + dy * dy;
}
i128 solveClosest(
    vector<Point>& p,
    vector<Point>& tmp,
    int l,
    int r
) {
    if (r - l <= 3) {
        i128 best = INF128;
        for (int i = l; i < r; ++i) {
            for (int j = i + 1; j < r; ++j) {
                best = min(best, dist2(p[i], p[j]));
            }
        }
        sort(
            p.begin() + l,
            p.begin() + r,
            [](const Point& a, const Point& b) {
                if (a.y != b.y) return a.y < b.y;
                return a.x < b.x;
            }
        );
        return best;
    }
    int m = (l + r) / 2;
    ll midX = p[m].x;
    i128 d = min(
        solveClosest(p, tmp, l, m),
        solveClosest(p, tmp, m, r)
    );
    merge(
        p.begin() + l,
        p.begin() + m,
        p.begin() + m,
        p.begin() + r,
        tmp.begin() + l,
        [](const Point& a, const Point& b) {
            if (a.y != b.y) return a.y < b.y;
            return a.x < b.x;
        }
    );
    copy(
        tmp.begin() + l,
        tmp.begin() + r,
        p.begin() + l
    );
    vector<Point> strip;
    strip.reserve(r - l);
    for (int i = l; i < r; ++i) {
        i128 dx = (i128)p[i].x - midX;
        if (dx * dx < d) {
            strip.push_back(p[i]);
        }
    }
    for (int i = 0; i < (int)strip.size(); ++i) {
        for (int j = i + 1; j < (int)strip.size(); ++j) {
            i128 dy = (i128)strip[j].y - strip[i].y;
            if (dy * dy >= d) break;
            d = min(d, dist2(strip[i], strip[j]));
        }
    }
    return d;
}
void print128(i128 x) {
    if (x == 0) {
        cout << 0;
        return;
    }
    string s;
    while (x > 0) {
        s.push_back(char('0' + x % 10));
        x /= 10;
    }
    reverse(s.begin(), s.end());
    cout << s;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Point> p(n);
    for (auto &pt : p) {
        cin >> pt.x >> pt.y;
    }
    if (n < 2) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    sort(p.begin(), p.end());
    vector<Point> tmp(n);
    i128 answer = solveClosest(p, tmp, 0, n);
    print128(answer);
    cout << '\n';
    return 0;
}