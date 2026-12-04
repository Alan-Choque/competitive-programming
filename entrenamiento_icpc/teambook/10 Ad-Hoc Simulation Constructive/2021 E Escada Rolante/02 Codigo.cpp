#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    long long finish = -1;
    int dir = -1;
    bool waiting = false;
    for (int i = 0; i < n; ++i) {
        long long t;
        int d;
        cin >> t >> d;
        while (dir != -1 && finish < t) {
            if (waiting) {
                dir ^= 1;
                finish += 10;
                waiting = false;
            } else {
                dir = -1;
            }
        }
        if (dir == -1) {
            dir = d;
            finish = t + 10;
        } else if (dir == d) {
            finish = t + 10;
        } else {
            waiting = true;
        }
    }
    if (waiting) finish += 10;
    cout << finish << '\n';
    return 0;
}