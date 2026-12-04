#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
// Min CHT.
// Requisitos:
// 1) pendientes insertadas en orden estrictamente decreciente;
// 2) consultas x en orden no decreciente.
struct Line {
    ll m, b;
    i128 eval(ll x) const {
        return (i128)m * x + b;
    }
};
struct MonotoneCHT {
    deque<Line> hull;
    static bool bad(const Line& a, const Line& b, const Line& c) {
        // Interseccion(a,b) >= Interseccion(b,c)
        return (i128)(b.b - a.b) * (b.m - c.m)
             >= (i128)(c.b - b.b) * (a.m - b.m);
    }
    void addLine(ll m, ll b) {
        Line cur{m, b};
        if (!hull.empty() && hull.back().m == m) {
            if (hull.back().b <= b) return;
            hull.pop_back();
        }
        while (hull.size() >= 2 &&
               bad(hull[hull.size() - 2], hull.back(), cur)) {
            hull.pop_back();
        }
        hull.push_back(cur);
    }
    i128 query(ll x) {
        while (hull.size() >= 2 &&
               hull[0].eval(x) >= hull[1].eval(x)) {
            hull.pop_front();
        }
        return hull.front().eval(x);
    }
};
void print128(i128 x) {
    if (x < 0) {
        cout << '-';
        x = -x;
    }
    if (x == 0) {
        cout << 0;
        return;
    }
    string s;
    while (x > 0) {
        s.push_back(char('0' + x % 10));
        x /= 10;
    }
    reverse(s.begin(), s.end());
    cout << s;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    MonotoneCHT cht;
    // Las pendientes deben venir en orden decreciente.
    for (int i = 0; i < n; ++i) {
        ll m, b;
        cin >> m >> b;
        cht.addLine(m, b);
    }
    // Los x deben venir en orden no decreciente.
    while (q--) {
        ll x;
        cin >> x;
        print128(cht.query(x));
        cout << '\n';
    }
    return 0;
}