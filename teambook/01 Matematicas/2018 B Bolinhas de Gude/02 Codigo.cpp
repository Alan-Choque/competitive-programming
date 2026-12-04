#include <bits/stdc++.h>
using namespace std;
int memo[101][101];
bool safeState(int a, int b) {
    return a > 0 && b > 0 && a != b;
}
int grundy(int a, int b) {
    if (a > b) swap(a, b);
    int &res = memo[a][b];
    if (res != -1) return res;
    vector<char> seen(512, 0);
    for (int u = 1; u <= b; ++u) {
        if (u <= a && safeState(a - u, b))
            seen[grundy(a - u, b)] = 1;
        if (safeState(a, b - u))
            seen[grundy(a, b - u)] = 1;
        if (u <= a && safeState(a - u, b - u))
            seen[grundy(a - u, b - u)] = 1;
    }
    res = 0;
    while (res < (int)seen.size() && seen[res]) ++res;
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    memset(memo, -1, sizeof(memo));
    int n;
    cin >> n;
    int xr = 0;
    for (int i = 0; i < n; ++i) {
        int l, c;
        cin >> l >> c;
        if (l == c) {
            cout << "Y\n";
            return 0;
        }
        xr ^= grundy(l, c);
    }
    cout << (xr ? "Y\n" : "N\n");
}
