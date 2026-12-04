#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    long long target;
    cin >> n >> target;
    vector<pair<long long,int>> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i].first;
        a[i].second = i;
    }
    sort(a.begin(), a.end());
    int l = 0;
    int r = n - 1;
    while (l < r) {
        long long sum = a[l].first + a[r].first;
        if (sum == target) {
            cout << a[l].second + 1
                 << ' '
                 << a[r].second + 1
                 << '\n';
            return 0;
        }
        if (sum < target) {
            ++l;
        } else {
            --r;
        }
    }
    cout << "IMPOSSIBLE\n";
    return 0;
}