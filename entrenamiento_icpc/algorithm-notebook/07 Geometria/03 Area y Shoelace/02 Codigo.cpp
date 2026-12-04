#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
struct Point {
    ll x, y;
};
i128 polygonArea2(const vector<Point>& p) {
    i128 s = 0;
    int n = (int)p.size();
    for (int i = 0; i < n; ++i) {
        int j = (i + 1) % n;
        s += (i128)p[i].x * p[j].y
           - (i128)p[i].y * p[j].x;
    }
    if (s < 0) s = -s;
    return s;
}
void printHalf(i128 x) {
    // imprime x/2 para x >= 0
    auto printInt128 = [](i128 v) {
        if (v == 0) {
            cout << 0;
            return;
        }
        string s;
        while (v > 0) {
            s.push_back(char('0' + v % 10));
            v /= 10;
        }
        reverse(s.begin(), s.end());
        cout << s;
    };
    printInt128(x / 2);
    cout << (x & 1 ? ".5\n" : ".0\n");
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Point> p(n);
    for (auto &q : p) cin >> q.x >> q.y;
    printHalf(polygonArea2(p));
    return 0;
}