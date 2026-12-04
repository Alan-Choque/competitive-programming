#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, p;
    cin >> n >> p;
    vector<vector<int>> board(n, vector<int>(n, 0));
    for (int i = 0; i < p; ++i) {
        int r, c;
        cin >> r >> c;
        board[--r][--c] = 1;
    }
    for (int i = 0; i < p; ++i) {
        int r, c;
        cin >> r >> c;
        board[--r][--c] = 2;
    }
    vector<vector<int>> noBlack(n + 1, vector<int>(n + 1, 0));
    vector<vector<int>> noWhite(n + 1, vector<int>(n + 1, 0));
    ll black = 0, white = 0;
    for (int r = n - 1; r >= 0; --r) {
        for (int c = n - 1; c >= 0; --c) {
            if (board[r][c] != 1) {
                noBlack[r][c] = 1 + min({
                    noBlack[r + 1][c],
                    noBlack[r][c + 1],
                    noBlack[r + 1][c + 1]
                });
            }
            if (board[r][c] != 2) {
                noWhite[r][c] = 1 + min({
                    noWhite[r + 1][c],
                    noWhite[r][c + 1],
                    noWhite[r + 1][c + 1]
                });
            }
            black += max(0, noWhite[r][c] - noBlack[r][c]);
            white += max(0, noBlack[r][c] - noWhite[r][c]);
        }
    }
    cout << black << ' ' << white << '\n';
}