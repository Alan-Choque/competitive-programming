#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int digitSum(int x) {
    int s = 0;
    while (x > 0) {
        s += x % 10;
        x /= 10;
    }
    return s;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll k;
    cin >> n >> k;
    const int MAXV = 1000000;
    vector<ll> cnt(MAXV + 1, 0);
    int mx = 0;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        cnt[x]++;
        mx = max(mx, x);
    }
    for (int x = mx; x >= 1; --x) {
        if (cnt[x] == 0) continue;
        ll c = cnt[x];
        int s = digitSum(x);
        if (k <= c) {
            cout << s << '\n';
            return 0;
        }
        k -= c;
        cnt[x - s] += c;
    }
    cout << 0 << '\n';
    return 0;
}