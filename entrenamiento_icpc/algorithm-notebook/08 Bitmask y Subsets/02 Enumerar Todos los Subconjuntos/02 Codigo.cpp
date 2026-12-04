#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    int FULL = 1 << n;
    for (int mask = 0; mask < FULL; ++mask) {
        cout << "mask " << mask << ": ";
        int x = mask;
        while (x) {
            int bit = __builtin_ctz((unsigned)x);
            cout << bit << ' ';
            x &= x - 1;
        }
        cout << '\n';
    }
    return 0;
}