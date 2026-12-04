#include <bits/stdc++.h>
using namespace std;
const double INF = 1e100;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N; cin >> N;
    int V = 2 * N;
    vector<double> x(V), y(V);
    for (int i = 0; i < V; ++i) {
        cin >> x[i] >> y[i];
    }
    vector<vector<double>> dist(V, vector<double>(V, 0.0));
    for (int i = 0; i < V; ++i) {
        for (int j = i + 1; j < V; ++j) {
            dist[i][j] = dist[j][i] =
                hypot(x[i] - x[j], y[i] - y[j]);
        }
    }
    auto cutCost = [&](int a, int b) -> double {
        if (b == a + 1) return 0.0;
        return dist[a][b];
    };
    vector<vector<double>> dp(V, vector<double>(V, INF));
    for (int i = 0; i + 1 < V; ++i) {
        dp[i][i + 1] = 0.0;
    }
    for (int len = 4; len <= V; len += 2) {
        for (int i = 0; i + len <= V; ++i) {
            int j = i + len - 1;
            for (int a = i + 1; a < j; a += 2) {
                for (int b = a + 1; b < j; b += 2) {
                    double cand =
                        dp[i][a] +
                        dp[a][b] +
                        dp[b][j] +
                        cutCost(i, a) +
                        cutCost(a, b) +
                        cutCost(b, j);
                    dp[i][j] = min(dp[i][j], cand);
                }
            }
        }
    }
    cout << fixed << setprecision(4) << dp[0][V - 1] << '\n';
}