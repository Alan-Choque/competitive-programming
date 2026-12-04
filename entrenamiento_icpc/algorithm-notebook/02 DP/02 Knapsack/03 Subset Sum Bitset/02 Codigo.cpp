#include <bits/stdc++.h>
using namespace std;
const int MAXS = 200000;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    bitset<MAXS + 1> possible;
    possible[0] = 1;
    for (int i = 0; i < n; ++i) {
        int x;
        cin >> x;
        possible |= (possible << x);
    }
    int q;
    cin >> q;
    while (q--) {
        int s;
        cin >> s;
        cout << (s <= MAXS && possible[s] ? "YES\n" : "NO\n");
    }
    return 0;
}