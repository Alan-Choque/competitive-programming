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
i128 dist2(Point a, Point b) {
    i128 dx = (i128)a.x - b.x;
    i128 dy = (i128)a.y - b.y;
    return dx * dx + dy * dy;
}
// Entrada: hull convexo en orden CCW, sin repetir el primero.
i128 diameterSquared(const vector<Point>& p) {
    int n = (int)p.size();
    if (n <= 1) return 0;
    if (n == 2) return dist2(p[0], p[1]);
    i128 ans = 0;
    int j = 1;
    for (int i = 0; i < n; ++i) {
        int ni = (i + 1) % n;
        while (true) {
            int nj = (j + 1) % n;
            i128 cur = cross(p[i], p[ni], p[j]);
            if (cur < 0) cur = -cur;
            i128 nxt = cross(p[i], p[ni], p[nj]);
            if (nxt < 0) nxt = -nxt;
            if (nxt > cur) j = nj;
            else break;
        }
        ans = max(ans, dist2(p[i], p[j]));
        ans = max(ans, dist2(p[ni], p[j]));
    }
    return ans;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Point> hull(n);
    for (auto &p : hull) cin >> p.x >> p.y;
    i128 ans = diameterSquared(hull);
    // Para simplificar la plantilla, asumimos que cabe en unsigned long long.
    unsigned long long out = (unsigned long long)ans;
    cout << out << '\n';
    return 0;
}