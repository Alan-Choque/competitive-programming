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
int sgn(i128 x) {
    return (x > 0) - (x < 0);
}
bool onSegment(Point a, Point b, Point p) {
    if (cross(a, b, p) != 0) return false;
    return min(a.x, b.x) <= p.x && p.x <= max(a.x, b.x)
        && min(a.y, b.y) <= p.y && p.y <= max(a.y, b.y);
}
bool intersect(Point a, Point b, Point c, Point d) {
    i128 c1 = cross(a, b, c);
    i128 c2 = cross(a, b, d);
    i128 c3 = cross(c, d, a);
    i128 c4 = cross(c, d, b);
    int o1 = sgn(c1);
    int o2 = sgn(c2);
    int o3 = sgn(c3);
    int o4 = sgn(c4);
    if (o1 == 0 && onSegment(a, b, c)) return true;
    if (o2 == 0 && onSegment(a, b, d)) return true;
    if (o3 == 0 && onSegment(c, d, a)) return true;
    if (o4 == 0 && onSegment(c, d, b)) return true;
    return o1 != o2 && o3 != o4;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Point a, b, c, d;
    cin >> a.x >> a.y >> b.x >> b.y;
    cin >> c.x >> c.y >> d.x >> d.y;
    cout << (intersect(a, b, c, d) ? "YES\n" : "NO\n");
    return 0;
}