#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N; cin >> N;
    vector<pair<ll,ll>> p(N);
    for (auto &[x, y] : p) {
        cin >> x >> y;
    }
    sort(p.begin(), p.end());
    vector<ll> y(N);
    for (int i = 0; i < N; ++i) {
        y[i] = p[i].second;
    }
    ll answer = 0;
    const ll INF = (1LL << 62);
    for (int i = 0; i < N; ++i) {
        ll minAbove = INF;
        ll maxBelow = -INF;
        for (int j = i + 1; j < N; ++j) {
            if (y[j] > y[i]) {
                if (y[j] < minAbove) {
                    ++answer;
                    minAbove = y[j];
                }
            } else {
                if (y[j] > maxBelow) {
                    ++answer;
                    maxBelow = y[j];
                }
            }
        }
    }
    cout << answer << '\n';
}