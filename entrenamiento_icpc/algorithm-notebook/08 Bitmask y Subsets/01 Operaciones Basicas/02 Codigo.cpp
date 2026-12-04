#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    unsigned long long mask = 0;
    unsigned long long FULL = (n == 64 ? ~0ULL : ((1ULL << n) - 1));
    while (q--) {
        string op;
        int i;
        cin >> op >> i;
        if (op == "add") {
            mask |= 1ULL << i;
        } else if (op == "erase") {
            mask &= ~(1ULL << i);
        } else if (op == "toggle") {
            mask ^= 1ULL << i;
        } else if (op == "has") {
            cout << ((mask >> i) & 1ULL) << '\n';
        }
    }
    cout << __builtin_popcountll(mask) << '\n';
    cout << (FULL ^ mask) << '\n';
    return 0;
}