#include <bits/stdc++.h>
using namespace std;
const int MAXV = 2005;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int m, n;
    cin >> m >> n;
    string line;
    getline(cin, line);
    vector<bitset<MAXV>> a(m);
    vector<int> rhs(m, 0);
    for (int i = 0; i < m; ++i) {
        getline(cin, line);
        int negParity = 0;
        for (int p = 0; p < (int)line.size(); ++p) {
            if (line[p] != 'x') continue;
            bool neg = p >= 4 && line.substr(p - 4, 4) == "not ";
            if (neg) negParity ^= 1;
            int q = p + 1;
            int id = 0;
            while (q < (int)line.size() && isdigit((unsigned char)line[q])) {
                id = id * 10 + (line[q] - '0');
                ++q;
            }
            a[i].flip(id - 1);
            p = q - 1;
        }
        rhs[i] = 1 ^ negParity;
    }
    vector<int> pivotRow(n, -1);
    int row = 0;
    for (int col = n - 1; col >= 0 && row < m; --col) {
        int sel = -1;
        for (int i = row; i < m; ++i) {
            if (a[i][col]) {
                sel = i;
                break;
            }
        }
        if (sel == -1) continue;
        swap(a[row], a[sel]);
        swap(rhs[row], rhs[sel]);
        for (int i = 0; i < m; ++i) {
            if (i != row && a[i][col]) {
                a[i] ^= a[row];
                rhs[i] ^= rhs[row];
            }
        }
        pivotRow[col] = row;
        ++row;
    }
    for (int i = 0; i < m; ++i) {
        if (a[i].none() && rhs[i]) {
            cout << "impossible\n";
            return 0;
        }
    }
    vector<int> x(n, 0);
    for (int col = 0; col < n; ++col) {
        if (pivotRow[col] == -1) {
            x[col] = 1;
            continue;
        }
        int r = pivotRow[col];
        int val = rhs[r];
        for (int j = 0; j < col; ++j)
            if (a[r][j] && x[j]) val ^= 1;
        x[col] = val;
    }
    for (int v : x) cout << (v ? 'T' : 'F');
    cout << '\n';
}