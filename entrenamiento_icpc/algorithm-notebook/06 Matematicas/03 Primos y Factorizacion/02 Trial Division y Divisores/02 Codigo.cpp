#include <bits/stdc++.h>
using namespace std;
using ll = long long;
vector<pair<ll,int>> factor_trial(ll n) {
    vector<pair<ll,int>> f;
    for (ll p = 2; (__int128)p * p <= n; ++p) {
        if (n % p != 0) continue;
        int e = 0;
        while (n % p == 0) {
            n /= p;
            ++e;
        }
        f.push_back({p, e});
    }
    if (n > 1) f.push_back({n, 1});
    return f;
}
void gen_divisors(
    int idx,
    ll cur,
    const vector<pair<ll,int>>& f,
    vector<ll>& out
) {
    if (idx == (int)f.size()) {
        out.push_back(cur);
        return;
    }
    auto [p, e] = f[idx];
    ll mul = 1;
    for (int k = 0; k <= e; ++k) {
        gen_divisors(idx + 1, cur * mul, f, out);
        mul *= p;
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll n;
    cin >> n;
    auto f = factor_trial(n);
    vector<ll> divisors;
    gen_divisors(0, 1, f, divisors);
    sort(divisors.begin(), divisors.end());
    cout << divisors.size() << '\n';
    for (ll d : divisors) cout << d << ' ';
    cout << '\n';
    return 0;
}