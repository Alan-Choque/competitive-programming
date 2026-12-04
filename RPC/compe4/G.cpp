#include <bits/stdc++.h>
using namespace std;
using ll = long long;


int main() {
    ios_base::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);
    ll P, H, T;
    cin >> P >> H >> T;

    if (T < P + H) {
        cout << 0 << '\n';
    } else {
        cout << 1 + (T - P - H) / max(P, H) << '\n';
    }

    return 0;
}
