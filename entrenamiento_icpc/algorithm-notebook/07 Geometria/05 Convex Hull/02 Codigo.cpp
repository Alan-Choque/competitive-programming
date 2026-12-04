#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
struct Point {
    ll x, y;
    bool operator<(const Point& o) const {
        if (x != o.x) return x < o.x;
        return y < o.y;
    }
    bool operator==(const Point& o) const {
        return x == o.x && y == o.y;
    }
};
i128 cross(Point a, Point b, Point c) {
    return (i128)(b.x - a.x) * (c.y - a.y)
         - (i128)(b.y - a.y) * (c.x - a.x);
}
vector<Point> convexHull(vector<Point> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    if (p.size() <= 1) return p;
    vector<Point> lower, upper;
    for (Point x : p) {
        while (lower.size() >= 2 &&
               cross(lower[lower.size() - 2], lower.back(), x) <= 0) {
            lower.pop_back();
        }
        lower.push_back(x);
    }
    for (int i = (int)p.size() - 1; i >= 0; --i) {
        Point x = p[i];
        while (upper.size() >= 2 &&
               cross(upper[upper.size() - 2], upper.back(), x) <= 0) {
            upper.pop_back();
        }
        upper.push_back(x);
    }
    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Point> p(n);
    for (auto &x : p) cin >> x.x >> x.y;
    auto hull = convexHull(p);
    cout << hull.size() << '\n';
    for (auto x : hull) {
        cout << x.x << ' ' << x.y << '\n';
    }
    return 0;
}