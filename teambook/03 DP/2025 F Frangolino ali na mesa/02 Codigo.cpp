#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
const ll INV2 = (MOD + 1) / 2;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, Q;
    cin >> N >> Q;
    vector<ll> X(Q + 1);
    for (int i = 1; i <= Q; ++i) {
        cin >> X[i];
    }
    vector<ll> h(Q + 2, 0);
    for (int i = Q; i >= 1; --i) {
        h[i] = (X[i] + h[i + 1]) % MOD;
        h[i] = h[i] * INV2 % MOD;
    }
    vector<ll> ans(N + 1, 0);
    ans[1] = h[1];
    for (int i = 1; i <= Q; ++i) {
        ll contribution = h[i + 1] * INV2 % MOD;
        ans[X[i]] += contribution;
        if (ans[X[i]] >= MOD) {
            ans[X[i]] -= MOD;
        }
    }
    for (int table = 1; table <= N; ++table) {
        cout << ans[table] << '\n';
    }
}