#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    vector<int> firstMovie(M, -1);
    vector<vector<int>> witness(N, vector<int>(N, -1));
    for (int movie = 0; movie < N; ++movie) {
        int cnt;
        cin >> cnt;
        while (cnt--) {
            int actor;
            cin >> actor;
            --actor;
            if (firstMovie[actor] == -1) {
                firstMovie[actor] = movie;
            } else {
                int other = firstMovie[actor];
                if (other != movie && witness[other][movie] == -1) {
                    witness[other][movie] = actor;
                    witness[movie][other] = actor;
                }
            }
        }
    }
    vector<vector<int>> g(N);
    for (int i = 0; i < N; ++i) {
        for (int j = i + 1; j < N; ++j) {
            if (witness[i][j] != -1) {
                g[i].push_back(j);
                g[j].push_back(i);
            }
        }
    }
    vector<vector<int>> parent(N, vector<int>(N, -1));
    for (int s = 0; s < N; ++s) {
        queue<int> q;
        parent[s][s] = s;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : g[u]) {
                if (parent[s][v] != -1) continue;
                parent[s][v] = u;
                q.push(v);
            }
        }
    }
    int Q;
    cin >> Q;
    while (Q--) {
        int x, y;
        cin >> x >> y;
        --x; --y;
        int s = firstMovie[x];
        int t = firstMovie[y];
        if (s == -1 || t == -1 || parent[s][t] == -1) {
            cout << -1 << '\n';
            continue;
        }
        vector<int> movies;
        for (int cur = t; ; cur = parent[s][cur]) {
            movies.push_back(cur);
            if (cur == s) break;
        }
        reverse(movies.begin(), movies.end());
        int actorCount = (int)movies.size() + 1;
        cout << actorCount << '\n';
        cout << x + 1;
        for (int i = 0; i < (int)movies.size(); ++i) {
            cout << ' ' << movies[i] + 1;
            if (i + 1 < (int)movies.size()) {
                cout << ' ' << witness[movies[i]][movies[i + 1]] + 1;
            }
        }
        cout << ' ' << y + 1 << '\n';
    }
}