#include <bits/stdc++.h>
using namespace std;
const int MAXV = 1005;
// Matriz aumentada:
// columnas 0..n-1 = variables
// columna n = RHS
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, n;
    cin >> m >> n;
    vector<bitset<MAXV>> a(m);
    for (int i = 0; i < m; ++i) {
        for (int j = 0; j < n; ++j) {
            int x;
            cin >> x;
            if (x & 1) a[i][j] = 1;
        }
        int b;
        cin >> b;
        a[i][n] = b & 1;
    }
    vector<int> where(n, -1);
    int row = 0;
    for (int col = 0; col < n && row < m; ++col) {
        int sel = -1;
        for (int i = row; i < m; ++i) {
            if (a[i][col]) {
                sel = i;
                break;
            }
        }
        if (sel == -1) continue;
        swap(a[sel], a[row]);
        where[col] = row;
        for (int i = 0; i < m; ++i) {
            if (i != row && a[i][col]) {
                a[i] ^= a[row];
            }
        }
        ++row;
    }
    for (int i = 0; i < m; ++i) {
        bool any = false;
        for (int j = 0; j < n; ++j) {
            any |= a[i][j];
        }
        if (!any && a[i][n]) {
            cout << "NO SOLUTION\n";
            return 0;
        }
    }
    vector<int> x(n, 0);
    for (int col = 0; col < n; ++col) {
        if (where[col] != -1) {
            x[col] = a[where[col]][n];
        }
    }
    cout << "SOLUTION\n";
    for (int v : x) cout << v << ' ';
    cout << '\n';
    return 0;
}