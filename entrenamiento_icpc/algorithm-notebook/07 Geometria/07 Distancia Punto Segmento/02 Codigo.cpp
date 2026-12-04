#include <bits/stdc++.h>
using namespace std;
struct Point {
    long double x, y;
    Point operator+(const Point& o) const {
        return {x + o.x, y + o.y};
    }
    Point operator-(const Point& o) const {
        return {x - o.x, y - o.y};
    }
    Point operator*(long double k) const {
        return {x * k, y * k};
    }
};
long double dot(Point a, Point b) {
    return a.x * b.x + a.y * b.y;
}
long double dist(Point a, Point b) {
    return hypotl(a.x - b.x, a.y - b.y);
}
long double pointSegmentDistance(Point p, Point a, Point b) {
    Point v = b - a;
    Point w = p - a;
    long double vv = dot(v, v);
    if (vv == 0) return dist(p, a);
    long double t = dot(w, v) / vv;
    t = max((long double)0, min((long double)1, t));
    Point q = a + v * t;
    return dist(p, q);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Point p, a, b;
    cin >> p.x >> p.y >> a.x >> a.y >> b.x >> b.y;
    cout << fixed << setprecision(12)
         << (double)pointSegmentDistance(p, a, b)
         << '\n';
    return 0;
}