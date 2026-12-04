#include <bits/stdc++.h>
using namespace std;
struct Interval {
    int l, r;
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
    int answer = 0;
    long long lastFinish = LLONG_MIN;
    for (auto [l, r] : a) {
        if ((long long)l < lastFinish) continue;
        ++answer;
        lastFinish = r;
    }
    cout << answer << '\n';
    return 0;
}