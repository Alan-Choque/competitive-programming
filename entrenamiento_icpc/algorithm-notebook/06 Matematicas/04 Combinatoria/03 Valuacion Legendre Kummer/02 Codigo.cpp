#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
ull vp_factorial(ull n, ull p) {
    ull ans = 0;
    while (n > 0) {
        n /= p;
        ans += n;
    }
    return ans;
}
ull vp_binomial(ull n, ull k, ull p) {
    if (k > n) return 0;
    return vp_factorial(n, p)
         - vp_factorial(k, p)
         - vp_factorial(n - k, p);
}
ull v2_binomial_by_popcount(ull n, ull k) {
    if (k > n) return 0;
    return __builtin_popcountll(k)
         + __builtin_popcountll(n - k)
         - __builtin_popcountll(n);
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ull n, k, p;
    cin >> n >> k >> p;
    cout << vp_binomial(n, k, p) << '\n';
    cout << v2_binomial_by_popcount(n, k) << '\n';
    return 0;
}