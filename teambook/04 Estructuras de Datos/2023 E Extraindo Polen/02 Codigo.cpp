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
    int N;
    ll K;
    cin >> N >> K;
    const int MAXV = 1000000;
    vector<ll> cnt(MAXV + 1, 0);
    int mx = 0;
    for (int i = 0; i < N; ++i) {
        int x;
        cin >> x;
        ++cnt[x];
        mx = max(mx, x);
    }
    for (int x = mx; x >= 1; --x) {
        ll c = cnt[x];
        if (c == 0) continue;
        int take = digitSum(x);
        if (K <= c) {
            cout << take << '\n';
            return 0;
        }
        K -= c;
        int nxt = x - take;
        cnt[nxt] += c;
    }
    cout << 0 << '\n';
}