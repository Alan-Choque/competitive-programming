#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<int> a(n), left(n), right(n);
    for (int &x : a) cin >> x;
    int prev = 0;
    for (int i = 0; i < n; ++i) {
        left[i] = min(a[i], prev + 1);
        prev = left[i];
    }
    prev = 0;
    int ans = 0;
    for (int i = n - 1; i >= 0; --i) {
        right[i] = min(a[i], prev + 1);
        prev = right[i];
        ans = max(ans, min(left[i], right[i]));
    }
    cout << ans << '\n';
}