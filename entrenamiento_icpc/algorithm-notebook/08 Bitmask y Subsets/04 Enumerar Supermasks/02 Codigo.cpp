#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, mask;
    cin >> n >> mask;
    int FULL = (1 << n) - 1;
    int freeBits = FULL ^ mask;
    for (int sub = freeBits; ; sub = (sub - 1) & freeBits) {
        int supermask = mask | sub;
        cout << supermask << '\n';
        if (sub == 0) break;
    }
    return 0;
}