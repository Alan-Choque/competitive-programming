#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    int LOG = 1;
    while ((1 << LOG) <= n) ++LOG;
    vector<vector<int>> up(LOG, vector<int>(n));
    up[0][0] = 0;
    for (int v = 1; v < n; ++v) {
        int p;
        cin >> p;
        --p;
        up[0][v] = p;
    }
    for (int j = 1; j < LOG; ++j) {
        for (int v = 0; v < n; ++v) {
            up[j][v] = up[j - 1][ up[j - 1][v] ];
        }
    }
    while (q--) {
        int v, k;
        cin >> v >> k;
        --v;
        for (int j = 0; j < LOG; ++j) {
            if ((k >> j) & 1) {
                v = up[j][v];
            }
        }
        cout << v + 1 << '\n';
    }
    return 0;
}