#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct TopL {
    int L;
    multiset<ll> low, high;
    ll sumHigh = 0;
    TopL(int L) : L(L) {}
    void rebalance() {
        while ((int)high.size() < L && !low.empty()) {
            auto it = prev(low.end());
            ll x = *it;
            low.erase(it);
            high.insert(x);
            sumHigh += x;
        }
        while ((int)high.size() > L) {
            auto it = high.begin();
            ll x = *it;
            high.erase(it);
            sumHigh -= x;
            low.insert(x);
        }
        while (!low.empty() && !high.empty()) {
            auto itLow = prev(low.end());
            auto itHigh = high.begin();
            if (*itLow <= *itHigh) break;
            ll a = *itLow;
            ll b = *itHigh;
            low.erase(itLow);
            high.erase(itHigh);
            low.insert(b);
            high.insert(a);
            sumHigh += a - b;
        }
    }
    void insert(ll x) {
        if ((int)high.size() < L) {
            high.insert(x);
            sumHigh += x;
        } else if (!high.empty() && x >= *high.begin()) {
            high.insert(x);
            sumHigh += x;
        } else {
            low.insert(x);
        }
        rebalance();
    }
    void eraseOne(ll x) {
        auto it = high.find(x);
        if (it != high.end()) {
            high.erase(it);
            sumHigh -= x;
        } else {
            it = low.find(x);
            low.erase(it);
        }
        rebalance();
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N; cin >> N;
    vector<ll> A(N), B(N);
    for (ll &x : A) cin >> x;
    for (ll &x : B) cin >> x;
    int K, L;
    cin >> K >> L;
    TopL ds(L);
    ll sumA = 0;
    // x = 0: all K cards are taken from the right.
    for (int i = N - K; i < N; ++i) {
        sumA += A[i];
        ds.insert(B[i]);
    }
    ll ans = sumA + ds.sumHigh;
    for (int x = 0; x < K; ++x) {
        int removeIndex = N - K + x;
        int addIndex = x;
        sumA -= A[removeIndex];
        ds.eraseOne(B[removeIndex]);
        sumA += A[addIndex];
        ds.insert(B[addIndex]);
        ans = max(ans, sumA + ds.sumHigh);
    }
    cout << ans << '\n';
}