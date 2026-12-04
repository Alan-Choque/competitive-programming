#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    const int LOG = 60;
    vector<array<int, LOG>> up(n);
    for (int v = 0; v < n; ++v) {
        int to;
        cin >> to;
        --to;
        up[v][0] = to;
    }
    for (int j = 1; j < LOG; ++j) {
        for (int v = 0; v < n; ++v) {
            up[v][j] = up[ up[v][j - 1] ][j - 1];
        }
    }
    while (q--) {
        int v;
        unsigned long long k;
        cin >> v >> k;
        --v;
        for (int j = 0; j < LOG; ++j) {
            if ((k >> j) & 1ULL) {
                v = up[v][j];
            }
        }
        cout << v + 1 << '\n';
    }
    return 0;
}