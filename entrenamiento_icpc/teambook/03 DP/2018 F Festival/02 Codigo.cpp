#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll NEG = -(1LL << 60);
struct Show {
    int start, finish, stage, value;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    vector<Show> shows;
    for (int stage = 0; stage < n; ++stage) {
        int m; cin >> m;
        for (int j = 0; j < m; ++j) {
            int s, f, v;
            cin >> s >> f >> v;
            shows.push_back({s, f, stage, v});
        }
    }
    sort(shows.begin(), shows.end(), [](const Show& a, const Show& b) {
        if (a.finish != b.finish) return a.finish < b.finish;
        return a.start < b.start;
    });
    int S = (int)shows.size();
    int MASKS = 1 << n;
    vector<int> finishes(S);
    for (int i = 0; i < S; ++i) {
        finishes[i] = shows[i].finish;
    }
    vector<vector<ll>> dp(S + 1, vector<ll>(MASKS, NEG));
    dp[0][0] = 0;
    for (int i = 0; i < S; ++i) {
        dp[i + 1] = dp[i];
        int p = upper_bound(
            finishes.begin(),
            finishes.begin() + i,
            shows[i].start
        ) - finishes.begin();
        int bit = 1 << shows[i].stage;
        for (int mask = 0; mask < MASKS; ++mask) {
            if (dp[p][mask] == NEG) continue;
            int nmask = mask | bit;
            dp[i + 1][nmask] = max(
                dp[i + 1][nmask],
                dp[p][mask] + shows[i].value
            );
        }
    }
    ll ans = dp[S][MASKS - 1];
    if (ans == NEG) cout << -1 << '\n';
    else cout << ans << '\n';
}