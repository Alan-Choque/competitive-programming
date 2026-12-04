#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
struct Point {
    ll x, y;
};
i128 cross(Point a, Point b, Point c) {
    return (i128)(b.x - a.x) * (c.y - a.y)
         - (i128)(b.y - a.y) * (c.x - a.x);
}
bool onSegment(Point a, Point b, Point p) {
    if (cross(a, b, p) != 0) return false;
    return min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x)
        && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}
// -1 = outside, 0 = boundary, 1 = inside
int pointInPolygon(const vector<Point>& poly, Point p) {
    bool inside = false;
    int n = (int)poly.size();
    for (int i = 0, j = n - 1; i < n; j = i++) {
        Point a = poly[j];
        Point b = poly[i];
        if (onSegment(a, b, p)) return 0;
        bool differentSides = (a.y > p.y) != (b.y > p.y);
        if (differentSides) {
            long double xCross =
                (long double)(b.x - a.x) * (p.y - a.y)
                / (long double)(b.y - a.y)
                + a.x;
            if ((long double)p.x < xCross) {
                inside = !inside;
            }
        }
    }
    return inside ? 1 : -1;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Point> poly(n);
    for (auto &p : poly) cin >> p.x >> p.y;
    Point q;
    cin >> q.x >> q.y;
    int ans = pointInPolygon(poly, q);
    if (ans == 1) cout << "INSIDE\n";
    else if (ans == 0) cout << "BOUNDARY\n";
    else cout << "OUTSIDE\n";
    return 0;
}