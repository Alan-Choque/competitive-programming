#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Point {
    ll x, y;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    ll XA, XB;
    cin >> N >> XA >> XB;
    vector<Point> p(N);
    for (auto &q : p) cin >> q.x >> q.y;
    vector<int> orderA(N), orderB(N);
    iota(orderA.begin(), orderA.end(), 0);
    iota(orderB.begin(), orderB.end(), 0);
    sort(orderA.begin(), orderA.end(), [&](int i, int j) {
        ll ux = p[i].x - XA, uy = p[i].y;
        ll vx = p[j].x - XA, vy = p[j].y;
        __int128 cross =
            (__int128)ux * vy -
            (__int128)uy * vx;
        return cross > 0;
    });
    sort(orderB.begin(), orderB.end(), [&](int i, int j) {
        ll ux = XB - p[i].x, uy = p[i].y;
        ll vx = XB - p[j].x, vy = p[j].y;
        __int128 cross =
            (__int128)ux * vy -
            (__int128)uy * vx;
        return cross > 0;
    });
    vector<int> rankB(N);
    for (int i = 0; i < N; ++i)
        rankB[orderB[i]] = i;
    vector<int> tails;
    for (int id : orderA) {
        int x = rankB[id];
        auto it = lower_bound(
            tails.begin(),
            tails.end(),
            x
        );
        if (it == tails.end())
            tails.push_back(x);
        else
            *it = x;
    }
    cout << tails.size() << '\n';
}