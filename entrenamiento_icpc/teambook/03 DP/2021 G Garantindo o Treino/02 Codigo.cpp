#include <bits/stdc++.h>
using namespace std;
using ll = long long;
vector<pair<ll,int>> fibs;
unordered_map<ll, char> memo;
bool possible(ll x) {
    if (x == 1) return true;
    auto it = memo.find(x);
    if (it != memo.end()) return it->second;
    for (auto [f, k] : fibs) {
        if (f > x) break;
        if (x % f == 0 && possible(x / f)) {
            return memo[x] = 1;
        }
    }
    return memo[x] = 0;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll N;
    cin >> N;
    vector<ll> F = {0, 1, 1};
    while (true) {
        __int128 nxt = (__int128)F[F.size() - 1] + F[F.size() - 2];
        if (nxt > (__int128)1000000000000000LL) break;
        F.push_back((ll)nxt);
    }
    for (int k = 3; k < (int)F.size(); ++k) {
        fibs.push_back({F[k], k});
    }
    memo.reserve(200000);
    memo.max_load_factor(0.7);
    if (!possible(N)) {
        cout << "IMPOSSIBLE\n";
        return 0;
    }
    string ans;
    ll cur = N;
    while (cur > 1) {
        bool found = false;
        for (int i = (int)fibs.size() - 1; i >= 0; --i) {
            auto [f, k] = fibs[i];
            if (f > cur || cur % f != 0) continue;
            if (possible(cur / f)) {
                ans.append(k - 2, 'A');
                ans.push_back('B');
                cur /= f;
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "IMPOSSIBLE\n";
            return 0;
        }
    }
    cout << ans << '\n';
}