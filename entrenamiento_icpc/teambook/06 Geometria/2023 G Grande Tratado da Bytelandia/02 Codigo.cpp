#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Point {
    ll x, y;
    int id;
};
ll cross(
    const Point& a,
    const Point& b,
    const Point& c
) {
    return
        (b.x - a.x) * (c.y - a.y) -
        (b.y - a.y) * (c.x - a.x);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<Point> p(N);
    for (int i = 0; i < N; ++i) {
        cin >> p[i].x >> p[i].y;
        p[i].id = i;
    }
    sort(p.begin(), p.end(), [](const Point& a, const Point& b) {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    });
    vector<Point> lower, upper;
    for (const Point& q : p) {
        while (
            lower.size() >= 2 &&
            cross(
                lower[lower.size() - 2],
                lower.back(),
                q
            ) < 0
        ) {
            lower.pop_back();
        }
        lower.push_back(q);
    }
    for (int i = N - 1; i >= 0; --i) {
        const Point& q = p[i];
        while (
            upper.size() >= 2 &&
            cross(
                upper[upper.size() - 2],
                upper.back(),
                q
            ) < 0
        ) {
            upper.pop_back();
        }
        upper.push_back(q);
    }
    vector<char> onBoundary(N, 0);
    for (const Point& q : lower) {
        onBoundary[q.id] = 1;
    }
    for (const Point& q : upper) {
        onBoundary[q.id] = 1;
    }
    bool first = true;
    for (int id = 0; id < N; ++id) {
        if (!onBoundary[id]) continue;
        if (!first) cout << ' ';
        first = false;
        cout << id + 1;
    }
    cout << '\n';
}