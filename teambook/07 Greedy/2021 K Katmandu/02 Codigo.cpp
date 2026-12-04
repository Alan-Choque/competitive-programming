#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T, D, M;
    cin >> T >> D >> M;
    int previous = 0;
    for (int i = 0; i < M; ++i) {
        int y;
        cin >> y;
        if (y - previous >= T) {
            cout << "Y\n";
            return 0;
        }
        previous = y;
    }
    if (D - previous >= T) {
        cout << "Y\n";
    } else {
        cout << "N\n";
    }
}