#include <bits/stdc++.h>
using namespace std;
struct Interval {
    long long l, r;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Interval> a(n);
    for (auto &x : a) cin >> x.l >> x.r;
    sort(a.begin(), a.end(), [](const Interval& x, const Interval& y) {
        if (x.r != y.r) return x.r < y.r;
        return x.l < y.l;
    });
    vector<long long> chosen;
    long long lastPoint = LLONG_MIN;
    for (auto [l, r] : a) {
        if (lastPoint >= l && lastPoint <= r) continue;
        lastPoint = r;
        chosen.push_back(lastPoint);
    }
    cout << chosen.size() << '\n';
    for (auto x : chosen) cout << x << ' ';
    cout << '\n';
    return 0;
}