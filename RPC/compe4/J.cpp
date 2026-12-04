#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using i128 = __int128_t;

const int INF = 1e9;

ll egcd(ll a, ll b, ll &x, ll &y) {
    if (!b) {
        x = 1;
        y = 0;
        return a;
    }
    ll x1, y1;
    ll g = egcd(b, a % b, x1, y1);
    x = y1;
    y = x1 - y1 * (a / b);
    return g;
}

ll invmod(ll a, ll mod) {
    ll x, y;
    egcd(a, mod, x, y);
    x %= mod;
    if (x < 0) x += mod;
    return x;
}

void print128(i128 x) {
    if (x == 0) {
        cout << 0 << '\n';
        return;
    }
    string s;
    while (x > 0) {
        s.push_back(char('0' + x % 10));
        x /= 10;
    }
    reverse(s.begin(), s.end());
    cout << s << '\n';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll N, E;
    cin >> N >> E;
    if(E + E - 1 == N) {cout << "infinity" << '\n' ; return 0;}
    ll M = 2 * N;
    vector<int> mejor(N, INF);
    for (ll k = 1; k <= M; k++) {
        ll g = gcd(k, M);
        ll q = M / g;
        ll rhs = (k - 1) % q;
        ll d = gcd(2LL, q);
        if (rhs % d) continue;
        ll mod = q / d;
        ll a = 2 / d;
        ll b = rhs / d;
        ll base;
        if (mod == 1) base = 0;
        else base = b * invmod(a, mod) % mod;
        for (ll r = base; r < N; r += mod) {
            mejor[r] = min(mejor[r], (int)k);
        }
    }
    i128 res = 0;
    vector<int> posici(N, -1);
    vector<ll> ks;
    while (true) {
        int r = E % N;
        ll k = mejor[r];
        if (k == INF || k > E) {
            res += (i128)E * (E + 1) / 2;
            print128(res);
            return 0;
        }
        if (k <= 2) {
            cout << "infinity\n";
            return 0;
        }
        if (posici[r] != -1) {
            int ini = posici[r];
            ll pref = 0;
            ll target = 0;
            i128 A = 0, B = 0;
            for (int i = ini; i < (int)ks.size(); i++) {
                ll kk = ks[i];
                target = max(target, kk + pref);
                A += kk;
                B += -(i128)kk * pref - (i128)kk * (kk - 1) / 2;
                pref += kk - 2;
            }
            ll ciclodec = pref;
            if (ciclodec <= 0) {
                cout << "infinity\n";
                return 0;
            }
            if (E >= target) {
                ll ciclos = (E - target) / ciclodec + 1;
                res += (i128)ciclos * (A * E + B)
                     - (i128)A * ciclodec * ciclos * (ciclos - 1) / 2;
                E -= ciclos * ciclodec;
                continue;
            }
        }
        posici[r] = (int)ks.size();
        ks.push_back(k);
        res += (i128)k * (2 * (i128)E - k + 1) / 2;
        E = E - k + 2;
    }
}
