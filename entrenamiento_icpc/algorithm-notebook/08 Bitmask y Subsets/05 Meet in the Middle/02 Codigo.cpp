#include <bits/stdc++.h>
using namespace std;
using ll = long long;
vector<ll> subsetSums(const vector<ll>& a) {
    int n = (int)a.size();
    vector<ll> sums;
    sums.reserve(1ULL << n);
    for (int mask = 0; mask < (1 << n); ++mask) {
        ll s = 0;
        for (int i = 0; i < n; ++i) {
            if (mask >> i & 1) {
                s += a[i];
            }
        }
        sums.push_back(s);
    }
    return sums;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll limit;
    cin >> n >> limit;
    vector<ll> a(n);
    for (auto &x : a) cin >> x;
    int mid = n / 2;
    vector<ll> left(a.begin(), a.begin() + mid);
    vector<ll> right(a.begin() + mid, a.end());
    auto A = subsetSums(left);
    auto B = subsetSums(right);
    sort(B.begin(), B.end());
    ll best = LLONG_MIN;
    for (ll x : A) {
        auto it = upper_bound(B.begin(), B.end(), limit - x);
        if (it == B.begin()) continue;
        --it;
        best = max(best, x + *it);
    }
    cout << best << '\n';
    return 0;
}