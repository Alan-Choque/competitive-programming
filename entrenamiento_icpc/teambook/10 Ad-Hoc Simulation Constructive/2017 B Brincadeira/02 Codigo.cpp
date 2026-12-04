#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, T, X, Y;
    unsigned int state;
    cin >> N >> T >> state >> X >> Y;
    unsigned int tapMask = 0;
    for (int i = 0; i < T; ++i) {
        int bit;
        cin >> bit;
        tapMask |= 1u << bit;
    }
    vector<long long> first(X, -1);
    int prefix = 0;
    first[0] = 0;
    for (long long index = 0; ; ++index) {
        prefix = (
            prefix +
            (state % (unsigned int)X)
        ) % X;
        long long prefixIndex = index + 1;
        if (first[prefix] != -1) {
            if (prefixIndex - first[prefix] >= Y) {
                cout
                    << first[prefix]
                    << ' '
                    << index
                    << '\n';
                return 0;
            }
        } else {
            first[prefix] = prefixIndex;
        }
        unsigned int feedback =
            __builtin_parity(state & tapMask);
        state >>= 1;
        state |= feedback << (N - 1);
    }
}