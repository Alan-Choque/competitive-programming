#include <bits/stdc++.h>
using namespace std;
struct State {
    short special;
    short len;
};
bool better(const State& a, const State& b) {
    if (a.special != b.special) return a.special > b.special;
    return a.len > b.len;
}
State bestOf(State a, const State& b) {
    if (better(b, a)) a = b;
    return a;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    int n = (int)s.size();
    int k;
    cin >> k;
    vector<int> special(n, 0);
    for (int i = 0; i < k; ++i) {
        int p;
        cin >> p;
        special[p - 1] = 1;
    }
    vector<vector<State>> dp(
        n,
        vector<State>(n, State{0, 0})
    );
    for (int i = 0; i < n; ++i) {
        dp[i][i] = State{(short)special[i], 1};
    }
    for (int len = 2; len <= n; ++len) {
        for (int l = 0; l + len <= n; ++l) {
            int r = l + len - 1;
            State cur = bestOf(dp[l + 1][r], dp[l][r - 1]);
            if (s[l] == s[r]) {
                State inside{0, 0};
                if (l + 1 <= r - 1) {
                    inside = dp[l + 1][r - 1];
                }
                inside.special += special[l] + special[r];
                inside.len += 2;
                cur = bestOf(cur, inside);
            }
            dp[l][r] = cur;
        }
    }
    cout << dp[0][n - 1].len << '\n';
}