#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<long long> a(n), vals;
    for (auto &x : a) {
        cin >> x;
        vals.push_back(x);
    }
    sort(vals.begin(), vals.end());
    vals.erase(
        unique(vals.begin(), vals.end()),
        vals.end()
    );
    vector<int> compressed(n);
    for (int i = 0; i < n; ++i) {
        compressed[i] = lower_bound(
            vals.begin(),
            vals.end(),
            a[i]
        ) - vals.begin();
    }
    for (int x : compressed) cout << x << ' ';
    cout << '\n';
    return 0;
}