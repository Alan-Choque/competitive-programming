#include <bits/stdc++.h>
using namespace std;
bool binomialOdd(unsigned long long n, unsigned long long k) {
    return (k & ~n) == 0;
}
unsigned long long oddBinomialsInRow(unsigned long long n) {
    int bits = __builtin_popcountll(n);
    return 1ULL << bits;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    unsigned long long n, k;
    cin >> n >> k;
    cout << (binomialOdd(n, k) ? "ODD\n" : "EVEN\n");
    cout << oddBinomialsInRow(n) << '\n';
    return 0;
}