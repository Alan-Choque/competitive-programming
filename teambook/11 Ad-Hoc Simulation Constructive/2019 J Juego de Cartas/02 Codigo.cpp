#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    cin >> N >> K;
    --K;
    const string order = "A23456789DQJK";
    int id[256];
    fill(begin(id), end(id), -1);
    for (int i = 0; i < 13; ++i) {
        id[(unsigned char)order[i]] = i;
    }
    vector<array<int, 13>> cnt(N);
    for (auto &a : cnt) {
        a.fill(0);
    }
    for (int i = 0; i < N; ++i) {
        string s;
        cin >> s;
        for (char c : s) {
            ++cnt[i][id[(unsigned char)c]];
        }
    }
    int jokerOwner = K;
    bool blocked = true;
    int current = K;
    auto winner = [&]() -> int {
        for (int i = 0; i < N; ++i) {
            int normalCards = 0;
            int best = 0;
            for (int v = 0; v < 13; ++v) {
                normalCards += cnt[i][v];
                best = max(best, cnt[i][v]);
            }
            int totalCards =
                normalCards +
                (i == jokerOwner ? 1 : 0);
            if (
                totalCards == 4 &&
                normalCards == 4 &&
                best == 4
            ) {
                return i;
            }
        }
        return -1;
    };
    int initialWinner = winner();
    if (initialWinner != -1) {
        cout << initialWinner + 1 << '\n';
        return 0;
    }
    while (true) {
        int next = (current + 1) % N;
        if (
            current == jokerOwner &&
            !blocked
        ) {
            jokerOwner = next;
            blocked = true;
        } else {
            if (
                current == jokerOwner &&
                blocked
            ) {
                blocked = false;
            }
            int chosen = -1;
            int frequency = INT_MAX;
            for (int v = 0; v < 13; ++v) {
                if (
                    cnt[current][v] > 0 &&
                    cnt[current][v] < frequency
                ) {
                    frequency = cnt[current][v];
                    chosen = v;
                }
            }
            --cnt[current][chosen];
            ++cnt[next][chosen];
        }
        int w = winner();
        if (w != -1) {
            cout << w + 1 << '\n';
            return 0;
        }
        current = next;
    }
}