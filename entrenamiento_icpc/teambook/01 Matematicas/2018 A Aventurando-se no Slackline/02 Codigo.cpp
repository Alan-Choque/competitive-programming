#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
ll n, m;
vector<int> mu, primes;
vector<bool> comp;
ll isqrtll(ll x) {
    if (x <= 0) return 0;
    ll r = sqrtl((long double)x);
    while ((r + 1) * (r + 1) <= x) ++r;
    while (r * r > x) --r;
    return r;
}
void mobiusSieve(int lim) {
    mu.assign(lim + 1, 0);
    comp.assign(lim + 1, false);
    mu[1] = 1;
    for (int i = 2; i <= lim; ++i) {
        if (!comp[i]) {
            primes.push_back(i);
            mu[i] = -1;
        }
        for (int p : primes) {
            if (1LL * i * p > lim) break;
            comp[i * p] = true;
            if (i % p == 0) {
                mu[i * p] = 0;
                break;
            }
            mu[i * p] = -mu[i];
        }
    }
}

ll countUpToSq(ll sq) {
    if (sq < 1) return 0;
    ll ans = (n * (m - 1) + (n - 1) * m) % MOD;
    if (n <= 1 || m <= 1 || sq < 2) return ans;
    int lim = min<ll>({n - 1, m - 1, isqrtll(sq)});
    ll diag = 0;
    for (int d = 1; d <= lim; ++d) {
        if (mu[d] == 0) continue;
        ll maxA = min((n - 1) / d, isqrtll(sq) / d);
        ll cur = 0;
        for (ll a = 1; a <= maxA; ++a) {
            ll x = a * d;
            ll rem = sq - x * x;
            if (rem < d * d) break;
            ll q = min((m - 1) / d, isqrtll(rem) / d);
            if (q <= 0) continue;
            ll sumB = (q % MOD) * (m % MOD) % MOD;
            ll tri = q * (q + 1) / 2;
            sumB = (sumB - (d % MOD) * (tri % MOD)) % MOD;
            if (sumB < 0) sumB += MOD;
            cur = (cur + ((n - x) % MOD) * sumB) % MOD;
        }
        diag = (diag + mu[d] * cur) % MOD;
    }
    if (diag < 0) diag += MOD;
    ans = (ans + 2 * diag) % MOD;
    return ans;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll L, R;
    cin >> n >> m >> L >> R;
    if (n > m) swap(n, m);
    mobiusSieve((int)min(n, m));
    ll hi = countUpToSq(R * R);
    ll lo = countUpToSq(L * L - 1);
    cout << (hi - lo + MOD) % MOD << '\n';
}
