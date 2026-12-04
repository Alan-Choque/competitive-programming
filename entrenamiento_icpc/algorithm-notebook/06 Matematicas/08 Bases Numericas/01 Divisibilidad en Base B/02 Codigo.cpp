#include <bits/stdc++.h>
using namespace std;
int residueBaseDigits(
    const vector<long long>& digits,
    long long base,
    long long mod
) {
    long long r = 0;
    for (long long d : digits) {
        r = ((__int128)r * base + d) % mod;
    }
    return (int)r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    long long B;
    int n;
    cin >> B >> n;
    vector<long long> d(n);
    for (auto &x : d) cin >> x;
    cout << residueBaseDigits(d, B, B - 1) << '\n';
    cout << residueBaseDigits(d, B, B + 1) << '\n';
    return 0;
}