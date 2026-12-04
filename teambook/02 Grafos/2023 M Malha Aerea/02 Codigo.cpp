#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; cin >> n;
    vector<vector<long long>> c(n, vector<long long>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            cin >> c[i][j];
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
            for (int k = 0; k < n; ++k) {
                if (c[i][j] > c[i][k] + c[k][j]) {
                    cout << -1 << '\n';
                    return 0;
                }
            }
        }
    }
    int removable = 0;
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            bool redundant = false;
            for (int k = 0; k < n; ++k) {
                if (k == i || k == j) continue;
                if (c[i][j] == c[i][k] + c[k][j]) {
                    redundant = true;
                    break;
                }
            }
            removable += redundant;
        }
    }
    cout << removable << '\n';
}