#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<long long> mx(m, 0);
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < m; ++j) {
            long long x; cin >> x;
            mx[j] = max(mx[j], x);
        }
    }
    long long ans = 0;
    for (auto x : mx) ans += x;
    cout << ans << '\n';
}