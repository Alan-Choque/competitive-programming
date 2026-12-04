#include <bits/stdc++.h>
using namespace std;
using Cell = pair<int,int>;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int L, C;
    cin >> L >> C;
    vector<string> grid(L);
    for (string& row : grid) cin >> row;
    int N;
    cin >> N;
    vector<string> words(N);
    for (string& w : words) cin >> w;
    vector<vector<int>> hits(L, vector<int>(C, 0));
    auto sameFreq = [](const array<int,26>& a,
                       const array<int,26>& b) {
        return a == b;
    };
    for (const string& word : words) {
        int P = (int)word.size();
        array<int,26> target{};
        target.fill(0);
        for (char ch : word)
            ++target[ch - 'A'];
        vector<vector<char>> covered(L, vector<char>(C, 0));
        auto processLine = [&](const vector<Cell>& cells) {
            int len = (int)cells.size();
            if (len < P) return;
            array<int,26> cur{};
            cur.fill(0);
            for (int i = 0; i < P; ++i) {
                auto [r, c] = cells[i];
                ++cur[grid[r][c] - 'A'];
            }
            for (int start = 0; start + P <= len; ++start) {
                if (sameFreq(cur, target)) {
                    for (int j = 0; j < P; ++j) {
                        auto [r, c] = cells[start + j];
                        covered[r][c] = 1;
                    }
                }
                if (start + P == len) break;
                auto [r1, c1] = cells[start];
                auto [r2, c2] = cells[start + P];
                --cur[grid[r1][c1] - 'A'];
                ++cur[grid[r2][c2] - 'A'];
            }
        };
        // Rows.
        for (int r = 0; r < L; ++r) {
            vector<Cell> line;
            line.reserve(C);
            for (int c = 0; c < C; ++c)
                line.push_back({r, c});
            processLine(line);
        }
        // Columns.
        for (int c = 0; c < C; ++c) {
            vector<Cell> line;
            line.reserve(L);
            for (int r = 0; r < L; ++r)
                line.push_back({r, c});
            processLine(line);
        }
        // Diagonals down-right: starts on top row and left column.
        for (int sc = 0; sc < C; ++sc) {
            vector<Cell> line;
            for (int r = 0, c = sc; r < L && c < C; ++r, ++c)
                line.push_back({r, c});
            processLine(line);
        }
        for (int sr = 1; sr < L; ++sr) {
            vector<Cell> line;
            for (int r = sr, c = 0; r < L && c < C; ++r, ++c)
                line.push_back({r, c});
            processLine(line);
        }
        // Diagonals down-left: starts on top row and right column.
        for (int sc = 0; sc < C; ++sc) {
            vector<Cell> line;
            for (int r = 0, c = sc; r < L && c >= 0; ++r, --c)
                line.push_back({r, c});
            processLine(line);
        }
        for (int sr = 1; sr < L; ++sr) {
            vector<Cell> line;
            for (int r = sr, c = C - 1; r < L && c >= 0; ++r, --c)
                line.push_back({r, c});
            processLine(line);
        }
        for (int r = 0; r < L; ++r) {
            for (int c = 0; c < C; ++c) {
                hits[r][c] += covered[r][c];
            }
        }
    }
    int answer = 0;
    for (int r = 0; r < L; ++r) {
        for (int c = 0; c < C; ++c) {
            answer += (hits[r][c] >= 2);
        }
    }
    cout << answer << '\n';
}