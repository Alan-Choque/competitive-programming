#include <bits/stdc++.h>
using namespace std;
int N, M;
vector<vector<int>> a;
unordered_set<string> seen;
long long answer = 0;
string encode(vector<pair<int,int>>& cells) {
    sort(cells.begin(), cells.end());
    string s(cells.size(), '\0');
    for (int i = 0; i < (int)cells.size(); ++i) {
        s[i] = char((cells[i].first << 4) | cells[i].second);
    }
    return s;
}
void generate(
    const vector<pair<int,int>>& cells,
    int h,
    int w,
    const vector<int>& sums
) {
    int k = (int)cells.size();
    if (k == M) {
        answer = max<long long>(
            answer,
            *max_element(sums.begin(), sums.end())
        );
        return;
    }
    static const int dr[4] = {-1, 1, 0, 0};
    static const int dc[4] = {0, 0, -1, 1};
    vector<pair<int,int>> candidates;
    for (auto [r, c] : cells) {
        for (int z = 0; z < 4; ++z) {
            int nr = r + dr[z];
            int nc = c + dc[z];
            bool used = false;
            for (auto [x, y] : cells) {
                if (x == nr && y == nc) {
                    used = true;
                    break;
                }
            }
            if (used) continue;
            pair<int,int> q = {nr, nc};
            if (find(candidates.begin(), candidates.end(), q)
                == candidates.end()) {
                candidates.push_back(q);
            }
        }
    }
    int parentCols = N - w + 1;
    for (auto [nr, nc] : candidates) {
        int minR = min(0, nr);
        int minC = min(0, nc);
        int maxR = max(h - 1, nr);
        int maxC = max(w - 1, nc);
        int shiftR = -minR;
        int shiftC = -minC;
        int nh = maxR - minR + 1;
        int nw = maxC - minC + 1;
        if (nh > N || nw > N) continue;
        int qr = nr + shiftR;
        int qc = nc + shiftC;
        vector<pair<int,int>> child;
        child.reserve(k + 1);
        for (auto [r, c] : cells) {
            child.push_back({r + shiftR, c + shiftC});
        }
        child.push_back({qr, qc});
        string key = encode(child);
        if (!seen.insert(key).second) continue;
        int rows = N - nh + 1;
        int cols = N - nw + 1;
        vector<int> childSums(rows * cols);
        for (int r = 0; r < rows; ++r) {
            int pr = r + shiftR;
            for (int c = 0; c < cols; ++c) {
                int pc = c + shiftC;
                childSums[r * cols + c] =
                    sums[pr * parentCols + pc] +
                    a[r + qr][c + qc];
            }
        }
        generate(child, nh, nw, childSums);
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> M;
    a.assign(N, vector<int>(N));
    for (auto& row : a) {
        for (int& x : row) cin >> x;
    }
    vector<pair<int,int>> root = {{0, 0}};
    seen.reserve(70000);
    seen.max_load_factor(0.7);
    {
        auto tmp = root;
        seen.insert(encode(tmp));
    }
    vector<int> sums(N * N);
    for (int r = 0; r < N; ++r) {
        for (int c = 0; c < N; ++c) {
            sums[r * N + c] = a[r][c];
        }
    }
    generate(root, 1, 1, sums);
    cout << answer << '\n';
}