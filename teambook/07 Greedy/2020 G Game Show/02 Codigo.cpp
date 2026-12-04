#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int C;
    cin >> C;
    long long prefix = 0;
    long long best = 0;
    for (int i = 0; i < C; ++i) {
        long long x;
        cin >> x;
        prefix += x;
        best = max(best, prefix);
    }
    cout << 100 + best << '\n';
}