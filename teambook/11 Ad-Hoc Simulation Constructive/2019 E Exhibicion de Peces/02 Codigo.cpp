#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N; cin >> N;
    vector<pair<ll,ll>> maleTanks;
    vector<ll> femaleOnly;
    ll totalMales = 0;
    int emptyTanks = 0;
    for (int i = 0; i < N; ++i) {
        ll M, F;
        cin >> M >> F;
        totalMales += M;
        if (M == 0 && F == 0) {
            ++emptyTanks;
        } else if (M == 0) {
            femaleOnly.push_back(F);
        } else {
            maleTanks.push_back({M, F});
        }
    }
    if (totalMales == 0) {
        cout << 0 << '\n';
        return 0;
    }
    const ll INF = (1LL << 60);
    ll extra = INF;
    if (emptyTanks > 0) {
        int E = emptyTanks;
        int cap = E + 1;
        ll base = 0;
        for (auto [M, F] : maleTanks) {
            base += F - 1;
        }
        vector<ll> dp(cap + 1, INF);
        dp[0] = 0;
        for (auto [M, F] : maleTanks) {
            ll delta = M - (F - 1);
            vector<ll> ndp = dp;
            for (int w = 0; w <= cap; ++w) {
                if (dp[w] == INF) continue;
                int nw = (int)min<ll>(
                    cap,
                    (ll)w + M
                );
                ndp[nw] = min(
                    ndp[nw],
                    dp[w] + delta
                );
            }
            dp.swap(ndp);
        }
        ll best = INF;
        for (int w = 0; w <= cap; ++w) {
            if (dp[w] == INF) continue;
            best = min(
                best,
                dp[w] - min(E, w)
            );
        }
        extra = base + best;
    } else if (!femaleOnly.empty()) {
        ll noReactor = 0;
        ll hasReactor = INF;
        ll allDonor = 0;
        for (auto [M, F] : maleTanks) {
            ll reactorCost = F - 1;
            ll donorCost = M;
            ll nextNo =
                noReactor + donorCost;
            ll nextYes = min({
                hasReactor + donorCost,
                hasReactor + reactorCost,
                noReactor + reactorCost
            });
            noReactor = nextNo;
            hasReactor = nextYes;
            allDonor += donorCost;
        }
        ll cheapestFemaleOnlyReactor = INF;
        for (ll F : femaleOnly) {
            cheapestFemaleOnlyReactor =
                min(
                    cheapestFemaleOnlyReactor,
                    F - 1
                );
        }
        extra = min(
            hasReactor,
            allDonor + cheapestFemaleOnlyReactor
        );
    } else {
        // No hay tanques vacios ni tanques solo con hembras.
        // Todos los tanques tienen machos.
        // Necesitamos al menos un donador y al menos un reactor.
        ll dp[2][2] = {
            {0, INF},
            {INF, INF}
        };
        for (auto [M, F] : maleTanks) {
            ll ndp[2][2] = {
                {INF, INF},
                {INF, INF}
            };
            for (int hasDonor = 0; hasDonor < 2; ++hasDonor) {
                for (int hasReactor = 0; hasReactor < 2; ++hasReactor) {
                    ll cur = dp[hasDonor][hasReactor];
                    if (cur == INF) continue;
                    // Este tanque sera donador.
                    ndp[1][hasReactor] = min(
                        ndp[1][hasReactor],
                        cur + M
                    );
                    // Este tanque sera reactor.
                    ndp[hasDonor][1] = min(
                        ndp[hasDonor][1],
                        cur + (F - 1)
                    );
                }
            }
            for (int d = 0; d < 2; ++d) {
                for (int r = 0; r < 2; ++r) {
                    dp[d][r] = ndp[d][r];
                }
            }
        }
        extra = dp[1][1];
    }
    cout << totalMales + extra << '\n';
}