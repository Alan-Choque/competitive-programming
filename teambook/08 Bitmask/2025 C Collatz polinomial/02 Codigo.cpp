#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    unsigned long long mask = 0;
    for (int degree = N; degree >= 0; --degree) {
        int bit;
        cin >> bit;
        if (bit) mask |= 1ULL << degree;
    }
    long long ans = 0;
    while (mask != 1) {
        if (mask & 1ULL)
            mask = (mask << 1) ^ mask ^ 1ULL;
        else
            mask >>= 1;
        ++ans;
    }
    cout << ans << '\n';
}