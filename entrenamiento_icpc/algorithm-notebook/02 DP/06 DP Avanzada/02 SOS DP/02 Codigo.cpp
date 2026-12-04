#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    int FULL = 1 << n;
    vector<long long> f(FULL);
    for (int mask = 0; mask < FULL; ++mask) {
        cin >> f[mask];
    }
    // Al final:
    // f[mask] = sum_{sub subseteq mask} original[sub]
    for (int bit = 0; bit < n; ++bit) {
        for (int mask = 0; mask < FULL; ++mask) {
            if (mask >> bit & 1) {
                f[mask] += f[mask ^ (1 << bit)];
            }
        }
    }
    return 0;
}