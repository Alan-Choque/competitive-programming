#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int h, w;
    cin >> h >> w;
    vector<vector<int>> a(h, vector<int>(w));
    for (auto &row : a)
        for (int &x : row)
            cin >> x;
    vector<vector<char>> vis(h, vector<char>(w, 0));
    const int dr[4] = {-1, 1, 0, 0};
    const int dc[4] = {0, 0, -1, 1};
    int ans = h * w;
    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
            if (vis[r][c]) continue;
            int color = a[r][c];
            int sz = 0;
            queue<pair<int,int>> q;
            q.push({r, c});
            vis[r][c] = 1;
            while (!q.empty()) {
                auto [x, y] = q.front();
                q.pop();
                ++sz;
                for (int d = 0; d < 4; ++d) {
                    int nx = x + dr[d], ny = y + dc[d];
                    if (nx < 0 || nx >= h || ny < 0 || ny >= w) continue;
                    if (vis[nx][ny] || a[nx][ny] != color) continue;
                    vis[nx][ny] = 1;
                    q.push({nx, ny});
                }
            }
            ans = min(ans, sz);
        }
    }
    cout << ans << '\n';
}