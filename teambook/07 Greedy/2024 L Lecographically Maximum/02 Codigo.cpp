#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    const int BITS = 31;
    vector<int> count(BITS, 0);
    for (int i = 0; i < N; ++i) {
        int x;
        cin >> x;
        for (int b = 0; b < BITS; ++b) {
            count[b] += (x >> b) & 1;
        }
    }
    vector<int> answer(N, 0);
    for (int b = 0; b < BITS; ++b) {
        for (int i = 0; i < count[b]; ++i) {
            answer[i] |= 1 << b;
        }
    }
    for (int i = 0; i < N; ++i) {
        if (i) cout << ' ';
        cout << answer[i];
    }
    cout << '\n';
}