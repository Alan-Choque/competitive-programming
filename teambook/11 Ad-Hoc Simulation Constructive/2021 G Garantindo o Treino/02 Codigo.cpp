#include <bits/stdc++.h>
using namespace std;
using ll = long long;
vector<pair<ll, int>> fib;
unordered_map<ll, int> choiceMemo;
bool solve(ll x) {
    if (x == 1) return true;
    auto it = choiceMemo.find(x);
    if (it != choiceMemo.end()) return it->second != -1;
    for (int i = (int)fib.size() - 1; i >= 0; --i) {
        ll f = fib[i].first;
        if (f > x || x % f != 0) continue;
        if (solve(x / f)) {
            choiceMemo[x] = i;
            return true;
        }
    }
    choiceMemo[x] = -1;
    return false;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n;
    cin >> n;
    ll a = 1, b = 1;
    for (int k = 1;; ++k) {
        ll c = a + b;
        if (c > n) break;
        fib.push_back({c, k});
        a = b;
        b = c;
    }
    choiceMemo.reserve(1 << 15);
    if (!solve(n)) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    string ans;
    ll cur = n;
    while (cur > 1) {
        int id = choiceMemo[cur];
        ll f = fib[id].first;
        int k = fib[id].second;
        ans.append(k, 'A');
        ans.push_back('B');
        cur /= f;
    }
    cout << ans << '\n';
    return 0;
}