#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, x, y;
    cin >> N >> x >> y;
    int vx = __builtin_ctz((unsigned)x);
    int vy = __builtin_ctz((unsigned)y);
    cout << N - 1 - min(vx, vy) << '\n';
}