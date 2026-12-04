#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ull n;
    cin >> n;
    int bits = __builtin_popcountll(n);
    cout << (1ULL << bits) << '\n';
}