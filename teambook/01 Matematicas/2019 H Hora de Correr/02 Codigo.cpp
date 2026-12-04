#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll v, n;
    cin >> v >> n;
    ll total = v * n;
    for (int i = 1; i <= 9; i++) {
        if (i > 1) cout << ' ';
        cout << (i * total + 9) / 10;
    }
    cout << '\n';
}