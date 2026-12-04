#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int B, L;
    cin >> B >> L;
    vector<int> d(L);
    for (int &x : d) cin >> x;
    int mod = B + 1;
    int r = 0;
    for (int x : d) {
        r = (1LL * r * B + x) % mod;
    }
    if (r == 0) {
        cout << "0 0\n";
        return 0;
    }
    for (int i = 0; i < L; i++) {
        int power = L - 1 - i;
        int delta;
        if (power % 2 == 0)
            delta = r;
        else
            delta = mod - r;
        if (1 <= delta && delta <= d[i]) {
            cout << i + 1 << ' ' << d[i] - delta << '\n';
            return 0;
        }
    }
    cout << "-1 -1\n";
    return 0;
}