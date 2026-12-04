#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<ll> x(n), y(n);
    for (int i = 0; i < n; ++i) cin >> x[i] >> y[i];
    const ll INF = (1LL << 62);
    ll low = 1, high = INF;
    int sign = 1;
    ll add = 0;
    auto add_constraint = [&]() {
        if (sign == 1)
            low = max(low, 1 - add);
        else
            high = min(high, add - 1);
    };
    add_constraint();
    for (int i = 0; i + 1 < n; ++i) {
        ll d = llabs(x[i] - x[i + 1]) + llabs(y[i] - y[i + 1]);
        sign = -sign;
        add = d - add;
        add_constraint();
    }
    if (low > high || high < 1)
        cout << -1 << '\n';
    else
        cout << high << '\n';
}