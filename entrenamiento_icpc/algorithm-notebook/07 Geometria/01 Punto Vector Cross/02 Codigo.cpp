#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
struct Point {
    ll x, y;
    Point operator+(const Point& o) const {
        return {x + o.x, y + o.y};
    }
    Point operator-(const Point& o) const {
        return {x - o.x, y - o.y};
    }
};
i128 dot(Point a, Point b) {
    return (i128)a.x * b.x + (i128)a.y * b.y;
}
i128 cross(Point a, Point b) {
    return (i128)a.x * b.y - (i128)a.y * b.x;
}
i128 cross(Point a, Point b, Point c) {
    return cross(b - a, c - a);
}
int sign(i128 x) {
    return (x > 0) - (x < 0);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Point a, b, c;
    cin >> a.x >> a.y >> b.x >> b.y >> c.x >> c.y;
    cout << sign(cross(a, b, c)) << '\n';
    return 0;
}