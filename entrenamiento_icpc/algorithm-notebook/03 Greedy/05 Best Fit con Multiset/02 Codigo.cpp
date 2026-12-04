#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    multiset<long long> resources;
    for (int i = 0; i < n; ++i) {
        long long c;
        cin >> c;
        resources.insert(c);
    }
    while (q--) {
        long long need;
        cin >> need;
        auto it = resources.lower_bound(need);
        if (it == resources.end()) {
            cout << -1 << '\n';
        } else {
            cout << *it << '\n';
            resources.erase(it);
        }
    }
    return 0;
}