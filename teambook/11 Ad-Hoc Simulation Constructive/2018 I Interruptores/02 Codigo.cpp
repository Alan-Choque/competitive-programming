#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    vector<char> on(M + 1, 0);
    int L;
    cin >> L;
    int turnedOn = L;
    for (int i = 0; i < L; ++i) {
        int x;
        cin >> x;
        on[x] = 1;
    }
    vector<vector<int>> switches(N);
    for (int i = 0; i < N; ++i) {
        int K;
        cin >> K;
        switches[i].resize(K);
        for (int &lamp : switches[i]) {
            cin >> lamp;
        }
    }
    for (int press = 1; press <= 2 * N; ++press) {
        int id = (press - 1) % N;
        for (int lamp : switches[id]) {
            if (on[lamp]) {
                on[lamp] = 0;
                --turnedOn;
            } else {
                on[lamp] = 1;
                ++turnedOn;
            }
        }
        if (turnedOn == 0) {
            cout << press << '\n';
            return 0;
        }
    }
    cout << -1 << '\n';
}