#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
const ll INV2 = (MOD + 1) / 2;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    vector<ll> weight(n + 1, 0);
    vector<ll> last(n + 1, 0);
    vector<ll> ans(n + 1, 0);
    weight[1] = 1;
    ll scale = 1;
    ll invScale = 1;
    ll global = 0;
    auto materialize = [&](int i) {
        ll delta = (global - last[i] + MOD) % MOD;
        ans[i] = (ans[i] + weight[i] * delta) % MOD;
        last[i] = global;
    };
    for (int it = 0; it < q; ++it) {
        int x;
        cin >> x;
        ll add = (ll)x * INV2 % MOD * scale % MOD;
        global += add;
        if (global >= MOD) global -= MOD;
        materialize(x);
        weight[x] += invScale;
        if (weight[x] >= MOD) weight[x] -= MOD;
        scale = scale * INV2 % MOD;
        invScale = invScale * 2 % MOD;
    }
    for (int i = 1; i <= n; ++i) {
        materialize(i);
        cout << ans[i] << '\n';
    }
    return 0;
}