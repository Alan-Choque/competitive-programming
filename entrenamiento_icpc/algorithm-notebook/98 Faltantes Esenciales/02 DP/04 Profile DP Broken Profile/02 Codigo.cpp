#include <bits/stdc++.h>
using namespace std;
using ll = long long;
const ll MOD = 1000000007LL;
int H, W;
void generateTransitions(
    int row,
    int curMask,
    int nextMask,
    vector<int>& out
) {
    if (row == H) {
        out.push_back(nextMask);
        return;
    }
    if (curMask >> row & 1) {
        generateTransitions(
            row + 1,
            curMask,
            nextMask,
            out
        );
        return;
    }
    // Domino vertical dentro de la misma columna.
    if (row + 1 < H &&
        ((curMask >> (row + 1)) & 1) == 0) {
        int nmask =
            curMask
            | (1 << row)
            | (1 << (row + 1));
        generateTransitions(
            row + 2,
            nmask,
            nextMask,
            out
        );
    }
    // Domino horizontal hacia la siguiente columna.
    generateTransitions(
        row + 1,
        curMask | (1 << row),
        nextMask | (1 << row),
        out
    );
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> H >> W;
    if (H > W) swap(H, W);
    int FULL = 1 << H;
    vector<vector<int>> transitions(FULL);
    for (int mask = 0; mask < FULL; ++mask) {
        generateTransitions(
            0,
            mask,
            0,
            transitions[mask]
        );
    }
    vector<ll> dp(FULL, 0), ndp(FULL, 0);
    dp[0] = 1;
    for (int col = 0; col < W; ++col) {
        fill(ndp.begin(), ndp.end(), 0);
        for (int mask = 0; mask < FULL; ++mask) {
            if (dp[mask] == 0) continue;
            for (int nextMask : transitions[mask]) {
                ndp[nextMask] += dp[mask];
                if (ndp[nextMask] >= MOD) {
                    ndp[nextMask] -= MOD;
                }
            }
        }
        dp.swap(ndp);
    }
    cout << dp[0] << '\n';
    return 0;
}