#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct TopK {
    int k;
    multiset<ll> small, big;
    ll sumBig = 0;
    TopK(int k) : k(k) {}
    void rebalance() {
        while ((int)big.size() < k && !small.empty()) {
            auto it = prev(small.end());
            ll x = *it;
            small.erase(it);
            big.insert(x);
            sumBig += x;
        }
        while ((int)big.size() > k) {
            auto it = big.begin();
            ll x = *it;
            big.erase(it);
            sumBig -= x;
            small.insert(x);
        }
        while (!small.empty() && !big.empty()) {
            ll a = *prev(small.end());
            ll b = *big.begin();
            if (a <= b) break;
            small.erase(prev(small.end()));
            big.erase(big.begin());
            small.insert(b);
            big.insert(a);
            sumBig += a - b;
        }
    }
    void insert(ll x) {
        if (!big.empty() && x >= *big.begin()) {
            big.insert(x);
            sumBig += x;
        } else {
            small.insert(x);
        }
        rebalance();
    }
    void eraseOne(ll x) {
        auto it = big.find(x);
        if (it != big.end()) {
            sumBig -= x;
            big.erase(it);
        } else {
            it = small.find(x);
            if (it != small.end()) small.erase(it);
        }
        rebalance();
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int q, k;
    cin >> q >> k;
    TopK ds(k);
    while (q--) {
        char op;
        ll x;
        cin >> op >> x;
        if (op == '+') ds.insert(x);
        else ds.eraseOne(x);
        cout << ds.sumBig << '\n';
    }
    return 0;
}