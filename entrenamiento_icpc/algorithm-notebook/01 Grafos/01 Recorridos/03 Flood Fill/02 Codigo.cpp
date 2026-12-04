#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int h, w;
    cin >> h >> w;
    vector<string> a(h);
    for (auto &s : a) cin >> s;
    vector<vector<int>> vis(h, vector<int>(w, 0));
    int dr[4] = {-1, 1, 0, 0};
    int dc[4] = {0, 0, -1, 1};
    int components = 0;
    for (int r = 0; r < h; ++r) {
        for (int c = 0; c < w; ++c) {
            if (a[r][c] == '0' || vis[r][c]) continue;
            ++components;
            queue<pair<int,int>> q;
            q.push({r, c});
            vis[r][c] = 1;
            while (!q.empty()) {
                auto [x, y] = q.front();
                q.pop();
                for (int d = 0; d < 4; ++d) {
                    int nx = x + dr[d];
                    int ny = y + dc[d];
                    if (nx < 0 || nx >= h || ny < 0 || ny >= w) continue;
                    if (a[nx][ny] == '0' || vis[nx][ny]) continue;
                    vis[nx][ny] = 1;
                    q.push({nx, ny});
                }
            }
        }
    }
    cout << components << '\n';
    return 0;
}