#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n; string c;
    cin >> n >> c;
    bool any = false;
    for (char ch : c) any |= (ch == '1');
    if (!any) {
        cout << "00000000 0\n";
        return 0;
    }
    int best = INT_MAX;
    int bestB = -1;
    for (int value = 1; value < 256; ++value) {
        int b[8];
        for (int j = 0; j < 8; ++j)
            b[j] = (value >> (7 - j)) & 1;
        int first = 0;
        while (!b[first]) ++first;
        int freeCnt = 7 - first;
        int coef = 0;
        for (int d = 1; d <= freeCnt; ++d)
            if (b[first + d]) coef |= 1 << (d - 1);
        int histMask = freeCnt ? (1 << freeCnt) - 1 : 0;
        for (int initial = 0; initial < (1 << freeCnt); ++initial) {
            int cnt = __builtin_popcount((unsigned)initial);
            if (cnt >= best) continue;
            int hist = initial;
            bool pruned = false;
            for (char ch : c) {
                int prior = __builtin_parity((unsigned)(hist & coef));
                int use = (ch - '0') ^ prior;
                cnt += use;
                if (cnt >= best) {
                    pruned = true;
                    break;
                }
                if (freeCnt)
                    hist = ((hist << 1) & histMask) | use;
            }
            if (!pruned && cnt < best) {
                best = cnt;
                bestB = value;
            }
        }
    }
    for (int j = 7; j >= 0; --j)
        cout << ((bestB >> j) & 1);
    cout << ' ' << best << '\n';
}