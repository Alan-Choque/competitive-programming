#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    int games[2] = {0, 0};
    int points[2] = {0, 0};
    int server = 0;
    auto gameWon = [&](int p) {
        int q = p ^ 1;
        return points[p] == 10 || (points[p] >= 5 && points[p] - points[q] >= 2);
    };
    for (char c : s) {
        if (c == 'Q') {
            if (games[0] == 2) {
                cout << games[0] << " (winner) - " << games[1] << '\n';
            } else if (games[1] == 2) {
                cout << games[0] << " - " << games[1] << " (winner)\n";
            } else {
                cout << games[0] << " (" << points[0];
                if (server == 0) cout << '*';
                cout << ") - " << games[1] << " (" << points[1];
                if (server == 1) cout << '*';
                cout << ")\n";
            }
            continue;
        }
        if (games[0] == 2 || games[1] == 2) continue;
        int winner = (c == 'S' ? server : server ^ 1);
        points[winner]++;
        server = winner;
        if (gameWon(winner)) {
            games[winner]++;
            points[0] = points[1] = 0;
            server = winner;
        }
    }
    return 0;
}