#include <bits/stdc++.h>
using namespace std;
using Cell = pair<int,int>;
struct Shape {
    int rows = 0;
    int cols = 0;
    vector<uint32_t> mask;
};
vector<vector<vector<Cell>>> poly(11);
vector<vector<Shape>> shapes(11);
vector<Cell> normalizeShape(vector<Cell> cells) {
    sort(cells.begin(), cells.end());
    cells.erase(unique(cells.begin(), cells.end()), cells.end());
    int minR = INT_MAX;
    int minC = INT_MAX;
    for (auto [r, c] : cells) {
        minR = min(minR, r);
        minC = min(minC, c);
    }
    for (auto& [r, c] : cells) {
        r -= minR;
        c -= minC;
    }
    sort(cells.begin(), cells.end());
    return cells;
}
void precomputeShapes() {
    poly[1].push_back({{0, 0}});
    const int dr[4] = {1, -1, 0, 0};
    const int dc[4] = {0, 0, 1, -1};
    for (int n = 2; n <= 10; ++n) {
        vector<vector<Cell>> generated;
        for (const auto& prev : poly[n - 1]) {
            for (auto [r, c] : prev) {
                for (int d = 0; d < 4; ++d) {
                    auto cur = prev;
                    cur.push_back({r + dr[d], c + dc[d]});
                    cur = normalizeShape(move(cur));
                    if ((int)cur.size() == n) {
                        generated.push_back(move(cur));
                    }
                }
            }
        }
        sort(generated.begin(), generated.end());
        generated.erase(
            unique(generated.begin(), generated.end()),
            generated.end()
        );
        poly[n] = move(generated);
    }
    for (int n = 1; n <= 10; ++n) {
        shapes[n].reserve(poly[n].size());
        for (const auto& cells : poly[n]) {
            Shape s;
            for (auto [r, c] : cells) {
                s.rows = max(s.rows, r + 1);
                s.cols = max(s.cols, c + 1);
            }
            s.mask.assign(s.rows, 0);
            for (auto [r, c] : cells) {
                s.mask[r] |= 1u << c;
            }
            shapes[n].push_back(move(s));
        }
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    precomputeShapes();
    int T; cin >> T;
    while (T--) {
        int R, C, H, N;
        cin >> R >> C >> H >> N;
        vector<vector<int>> height(
            R,
            vector<int>(C)
        );
        for (auto& row : height) {
            for (int& x : row) {
                cin >> x;
            }
        }
        // occupied[z][r]:
        // bit c is 1 when the stack at (r,c) occupies vertical level z.
        vector<vector<uint32_t>> occupied(
            H,
            vector<uint32_t>(R, 0)
        );
        for (int r = 0; r < R; ++r) {
            for (int c = 0; c < C; ++c) {
                for (int z = 0; z < height[r][c]; ++z) {
                    occupied[z][r] |= 1u << c;
                }
            }
        }
        long long answer = 0;
        for (const Shape& s : shapes[N]) {
            if (s.rows > R || s.cols > C) {
                continue;
            }
            int best = H;
            for (int r0 = 0; r0 + s.rows <= R; ++r0) {
                for (int c0 = 0; c0 + s.cols <= C; ++c0) {
                    while (best > 0) {
                        bool collision = false;
                        for (int rr = 0; rr < s.rows; ++rr) {
                            uint32_t placed =
                                s.mask[rr] << c0;
                            if (
                                placed &
                                occupied[best - 1][r0 + rr]
                            ) {
                                collision = true;
                                break;
                            }
                        }
                        if (collision) {
                            break;
                        }
                        --best;
                    }
                    if (best == 0) {
                        break;
                    }
                }
                if (best == 0) {
                    break;
                }
            }
            answer += H - best;
        }
        cout << answer << '\n';
    }
}