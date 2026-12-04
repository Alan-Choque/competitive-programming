#include <bits/stdc++.h>
using namespace std;

#define ll long long
#define ld long double

struct Punto {
    ll x, y;
};

ll cruz(Punto a, Punto b, Punto c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

vector<Punto> casco_convexo(vector<Punto>& pts) {
    int n = (int)pts.size();
    if (n <= 2) return pts;
    sort(pts.begin(), pts.end(), [](Punto a, Punto b) {
        return a.x < b.x || (a.x == b.x && a.y < b.y);
    });
    vector<Punto> casco(2 * n);
    int k = 0;
    for (int i = 0; i < n; i++) {
        while (k >= 2 && cruz(casco[k - 2], casco[k - 1], pts[i]) <= 0) k--;
        casco[k++] = pts[i];
    }
    int t = k + 1;
    for (int i = n - 2; i >= 0; i--) {
        while (k >= t && cruz(casco[k - 2], casco[k - 1], pts[i]) <= 0) k--;
        casco[k++] = pts[i];
    }
    if (k > 1) casco.resize(k - 1);
    else casco.resize(k);
    return casco;
}

ld dist_cuadrada(Punto p, Punto a, Punto b) {
    ll dx = a.x - b.x;
    ll dy = a.y - b.y;
    ll l2 = dx * dx + dy * dy;
    if (l2 == 0) {
        ld ux = (ld)p.x - a.x;
        ld uy = (ld)p.y - a.y;
        return ux * ux + uy * uy;
    }
    ld vx = (ld)b.x - a.x;
    ld vy = (ld)b.y - a.y;
    ld wx = (ld)p.x - a.x;
    ld wy = (ld)p.y - a.y;
    ld t = (vx * wx + vy * wy) / (ld)l2;
    if (t < 0) t = 0;
    if (t > 1) t = 1;
    ld px = a.x + t * vx;
    ld py = a.y + t * vy;
    ld dx2 = (ld)p.x - px;
    ld dy2 = (ld)p.y - py;
    return dx2 * dx2 + dy2 * dy2;
}

ld area_segmento(ld r, ld d) {
    if (d >= r) return 0.0L;
    return r * r * acosl(d / r) - d * sqrtl(r * r - d * d);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    ld r;
    cin >> n >> r;

    vector<Punto> fresas(n);
    for (int i = 0; i < n; i++) cin >> fresas[i].x >> fresas[i].y;

    vector<Punto> casco = casco_convexo(fresas);
    int k = (int)casco.size();
    Punto o{0, 0};

    bool adentro = false;
    if (k >= 3) {
        adentro = true;
        int signo0 = 0;
        for (int i = 0; i < k; i++) {
            ll s = cruz(casco[i], casco[(i + 1) % k], o);
            if (s == 0) continue;
            int sg = (s > 0 ? 1 : -1);
            if (signo0 == 0) signo0 = sg;
            else if (sg != signo0) {
                adentro = false;
                break;
            }
        }
    }

    ld area;
    if (adentro) {
        ld d_min_sq = 1e60L;
        for (int i = 0; i < k; i++) {
            d_min_sq = min(d_min_sq, dist_cuadrada(o, casco[i], casco[(i + 1) % k]));
        }
        ld d = sqrtl(d_min_sq);
        area = area_segmento(r, d);
    } else {
        const ld PI = acosl(-1.0L);
        area = PI * r * r / 2.0L;
    }

    cout << fixed << setprecision(12) << area << "\n";
    return 0;
}
