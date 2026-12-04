#include <bits/stdc++.h>
using namespace std;
static const int MAXC = 1000;
static const int W = MAXC + 1;
// wallV[x][y] = wall on the vertical segment
// from (x,y) to (x,y+1).
// It separates cells (x-1,y) and (x,y).
static unsigned char wallV[MAXC + 2][MAXC + 1];
// wallH[x][y] = wall on the horizontal segment
// from (x,y) to (x+1,y).
// It separates cells (x,y-1) and (x,y).
static unsigned char wallH[MAXC + 1][MAXC + 2];
static unsigned char vis[W * W];
static int qbuf[W * W];
inline int ID(int x, int y) {
    return y * W + x;
}
int bfs(int sx, int sy) {
    int head = 0;
    int tail = 0;
    int s = ID(sx, sy);
    vis[s] = 1;
    qbuf[tail++] = s;
    int area = 0;
    while (head < tail) {
        int id = qbuf[head++];
        int y = id / W;
        int x = id - y * W;
        ++area;
        // Left: cross vertical line x.
        if (x > 0 && !wallV[x][y]) {
            int to = id - 1;
            if (!vis[to]) {
                vis[to] = 1;
                qbuf[tail++] = to;
            }
        }
        // Right: cross vertical line x+1.
        if (x < MAXC && !wallV[x + 1][y]) {
            int to = id + 1;
            if (!vis[to]) {
                vis[to] = 1;
                qbuf[tail++] = to;
            }
        }
        // Down: cross horizontal line y.
        if (y > 0 && !wallH[x][y]) {
            int to = id - W;
            if (!vis[to]) {
                vis[to] = 1;
                qbuf[tail++] = to;
            }
        }
        // Up: cross horizontal line y+1.
        if (y < MAXC && !wallH[x][y + 1]) {
            int to = id + W;
            if (!vis[to]) {
                vis[to] = 1;
                qbuf[tail++] = to;
            }
        }
    }
    return area;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    int px, py;
    cin >> px >> py;
    for (int i = 0; i < N; ++i) {
        int x, y;
        cin >> x >> y;
        if (px == x) {
            int lo = min(py, y);
            int hi = max(py, y);
            for (int yy = lo; yy < hi; ++yy) {
                wallV[x][yy] = 1;
            }
        } else {
            int lo = min(px, x);
            int hi = max(px, x);
            for (int xx = lo; xx < hi; ++xx) {
                wallH[xx][y] = 1;
            }
        }
        px = x;
        py = y;
    }
    // The component containing the artificial frame is the discarded
    // outside piece.
    bfs(0, 0);
    int answer = 0;
    for (int y = 0; y <= MAXC; ++y) {
        for (int x = 0; x <= MAXC; ++x) {
            int id = ID(x, y);
            if (!vis[id]) {
                answer = max(answer, bfs(x, y));
            }
        }
    }
    cout << answer << '\n';
}