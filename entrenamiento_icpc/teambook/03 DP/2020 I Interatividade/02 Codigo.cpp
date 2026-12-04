#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N; cin >> N;
    vector<vector<int>> children(N);
    for (int v = 1; v < N; ++v) {
        int p; cin >> p;
        --p;
        children[p].push_back(v);
    }
    vector<int> order;
    order.reserve(N);
    vector<int> st = {0};
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);
        for (int v : children[u]) {
            st.push_back(v);
        }
    }
    vector<ll> B(N, 0), D(N, 0);
    for (int oi = N - 1; oi >= 0; --oi) {
        int u = order[oi];
        int k = (int)children[u].size();
        if (k == 0) {
            B[u] = 1;
            D[u] = 1;
            continue;
        }
        vector<ll> pref(k + 1, 1), suff(k + 1, 1);
        for (int i = 0; i < k; ++i) {
            pref[i + 1] = pref[i] * B[children[u][i]] % MOD;
        }
        for (int i = k - 1; i >= 0; --i) {
            suff[i] = suff[i + 1] * B[children[u][i]] % MOD;
        }
        ll deficient = 0;
        for (int i = 0; i < k; ++i) {
            int v = children[u][i];
            ll others = pref[i] * suff[i + 1] % MOD;
            deficient = (deficient + D[v] * others) % MOD;
        }
        D[u] = deficient;
        B[u] = (pref[k] + D[u]) % MOD;
    }
    cout << B[0] << '\n';
}