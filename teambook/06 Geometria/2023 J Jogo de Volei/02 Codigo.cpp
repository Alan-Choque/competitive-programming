#include <bits/stdc++.h>
#include <boost/polygon/voronoi.hpp>
using namespace std;
using boost::polygon::construct_voronoi;
using boost::polygon::point_data;
using boost::polygon::voronoi_diagram;
struct P {
    int x, y;
    bool operator<(const P& o) const {
        if (x != o.x) return x < o.x;
        return y < o.y;
    }
    bool operator==(const P& o) const {
        return x == o.x && y == o.y;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    vector<pair<int,int>> corners(4);
    for (auto& [x, y] : corners) {
        cin >> x >> y;
    }
    int L = corners[0].first;
    int R = corners[0].first;
    int B = corners[0].second;
    int T = corners[0].second;
    for (auto [x, y] : corners) {
        L = min(L, x);
        R = max(R, x);
        B = min(B, y);
        T = max(T, y);
    }
    int N;
    cin >> N;
    vector<P> original(N);
    for (auto& p : original) {
        cin >> p.x >> p.y;
    }
    vector<P> aug;
    aug.reserve(5LL * N);
    for (const P& p : original) {
        aug.push_back(p);
        aug.push_back({2 * L - p.x, p.y});
        aug.push_back({2 * R - p.x, p.y});
        aug.push_back({p.x, 2 * B - p.y});
        aug.push_back({p.x, 2 * T - p.y});
    }
    sort(aug.begin(), aug.end());
    aug.erase(unique(aug.begin(), aug.end()), aug.end());
    vector<point_data<int>> sites;
    sites.reserve(aug.size());
    for (const P& p : aug) {
        sites.emplace_back(p.x, p.y);
    }
    voronoi_diagram<double> vd;
    construct_voronoi(
        sites.begin(),
        sites.end(),
        &vd
    );
    long double best2 = 0.0L;
    const long double EPS = 1e-9L;
    for (const auto& v : vd.vertices()) {
        long double x = v.x();
        long double y = v.y();
        if (
            x < (long double)L - EPS ||
            x > (long double)R + EPS ||
            y < (long double)B - EPS ||
            y > (long double)T + EPS
        ) {
            continue;
        }
        const auto* e = v.incident_edge();
        const auto* cell = e->cell();
        size_t idx = cell->source_index();
        long double dx =
            x - (long double)aug[idx].x;
        long double dy =
            y - (long double)aug[idx].y;
        long double d2 = dx * dx + dy * dy;
        if (d2 > best2) {
            best2 = d2;
        }
    }
    // Corners explicitly, both as a robustness fallback and because
    // degenerate Voronoi vertices can be omitted by a library.
    vector<pair<int,int>> rectCorners = {
        {L, B},
        {L, T},
        {R, B},
        {R, T}
    };
    for (auto [x, y] : rectCorners) {
        long double nearest2 =
            numeric_limits<long double>::infinity();
        for (const P& p : original) {
            long double dx = (long double)x - p.x;
            long double dy = (long double)y - p.y;
            nearest2 = min(
                nearest2,
                dx * dx + dy * dy
            );
        }
        best2 = max(best2, nearest2);
    }
    cout << fixed << setprecision(12)
         << sqrtl(best2)
         << '\n';
}