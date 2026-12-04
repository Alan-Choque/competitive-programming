#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<unsigned long long> basis(k, 0);
    int rank = 0;
    for (int i = 0; i < n; ++i) {
        unsigned long long mask = 0;
        for (int j = 0; j < k; ++j) {
            int x;
            cin >> x;
            if (x & 1) mask |= 1ULL << j;
        }
        for (int b = k - 1; b >= 0; --b) {
            if (((mask >> b) & 1ULL) == 0) continue;
            if (!basis[b]) {
                basis[b] = mask;
                ++rank;
                break;
            }
            mask ^= basis[b];
        }
    }
    bool impossible = (rank == k && n > k);
    cout << (impossible ? 'N' : 'S') << '\n';
}