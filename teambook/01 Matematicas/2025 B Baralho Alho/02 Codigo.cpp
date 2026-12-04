#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;
static ll modnorm(ll a, ll m) {
    a %= m;
    if (a < 0) a += m;
    return a;
}
static ll extgcd(ll a, ll b, ll &x, ll &y) {
    if (b == 0) {
        x = 1;
        y = 0;
        return a;
    }
    ll x1, y1;
    ll g = extgcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - (a / b) * y1;
    return g;
}
static bool crt_merge(ll r1, ll m1, ll r2, ll m2, ll &r, ll &m) {
    ll g = std::gcd(m1, m2);
    ll diff = r2 - r1;
    if (diff % g != 0) return false;
    ll a = m1 / g;
    ll mod = m2 / g;
    ll t = 0;
    if (mod != 1) {
        ll x, y;
        extgcd(a, mod, x, y);
        ll inv = modnorm(x, mod);
        ll rhs = modnorm(diff / g, mod);
        t = (ll)((i128)rhs * inv % mod);
    }
    i128 nm = (i128)m1 * (m2 / g);
    i128 nr = (i128)r1 + (i128)m1 * t;
    nr %= nm;
    if (nr < 0) nr += nm;
    r = (ll)nr;
    m = (ll)nm;
    return true;
}
static vector<int> cyclic_matches(const vector<ll>& a, const vector<ll>& b) {
    int n = (int)a.size();
    vector<int> pi(n, 0);
    for (int i = 1; i < n; ++i) {
        int j = pi[i - 1];
        while (j && a[i] != a[j]) j = pi[j - 1];
        if (a[i] == a[j]) ++j;
        pi[i] = j;
    }
    vector<int> matches;
    int j = 0;
    for (int t = 0; t < 2 * n - 1; ++t) {
        ll x = b[t % n];
        while (j && x != a[j]) j = pi[j - 1];
        if (x == a[j]) ++j;
        if (j == n) {
            int start = t - n + 1;
            if (start < n) matches.push_back(start);
            j = pi[j - 1];
        }
    }
    return matches;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    vector<ll> A(n), B(n);
    vector<int> P(n);
    for (auto &x : A) cin >> x;
    for (auto &x : B) cin >> x;
    for (auto &x : P) {
        cin >> x;
        --x;
    }
    vector<char> vis(n, 0);
    vector<pair<ll,ll>> congr;
    for (int s = 0; s < n; ++s) {
        if (vis[s]) continue;
        vector<int> cyc;
        int u = s;
        while (!vis[u]) {
            vis[u] = 1;
            cyc.push_back(u);
            u = P[u];
        }
        int m = (int)cyc.size();
        vector<ll> a(m), b(m);
        for (int i = 0; i < m; ++i) {
            a[i] = A[cyc[i]];
            b[i] = B[cyc[i]];
        }
        vector<int> valid = cyclic_matches(a, b);
        if (valid.empty()) {
            cout << "IMPOSSIVEL\n";
            return 0;
        }
        ll c = valid[0];
        ll period = m;
        for (int x : valid) period = std::gcd(period, (ll)abs(x - valid[0]));
        c %= period;
        congr.push_back({c, period});
    }
    const ll LIM = 1000000000LL;
    ll r = 0, mod = 1;
    for (size_t i = 0; i < congr.size(); ++i) {
        ll nr, nm;
        if (!crt_merge(r, mod, congr[i].first, congr[i].second, nr, nm)) {
            cout << "IMPOSSIVEL\n";
            return 0;
        }
        r = nr;
        mod = nm;
        if (r > LIM) {
            cout << "DEMAIS\n";
            return 0;
        }
        if (mod > LIM) {
            for (size_t j = i + 1; j < congr.size(); ++j) {
                auto [c, p] = congr[j];
                if (r % p != c) {
                    cout << "DEMAIS\n";
                    return 0;
                }
            }
            cout << r << '\n';
            return 0;
        }
    }
    cout << r << '\n';
}