#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int mask;
    cin >> mask;
    for (int sub = mask; ; sub = (sub - 1) & mask) {
        cout << sub << '\n';
        if (sub == 0) break;
    }
    return 0;
}