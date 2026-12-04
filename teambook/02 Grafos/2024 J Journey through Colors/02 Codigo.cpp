#include <bits/stdc++.h>
using namespace std;
struct DSU {
    vector<int> p, sz;
    DSU(int n = 0) : p(n), sz(n, 1) {
        iota(p.begin(), p.end(), 0);
    }
    int find(int x) {
        return p[x] == x ? x : p[x] = find(p[x]);
    }
    void unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) return;
        if (sz[a] < sz[b]) swap(a, b);
        p[b] = a;
        sz[a] += sz[b];
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, K;
    cin >> N >> M >> K;
    vector<int> U(M), V(M), C(M);
    vector<vector<int>> inc(N);
    for (int e = 0; e < M; ++e) {
        cin >> U[e] >> V[e] >> C[e];
        --U[e];
        --V[e];
        --C[e];
        inc[U[e]].push_back(e);
        inc[V[e]].push_back(e);
    }
    for (int v = 0; v < N; ++v) {
        if ((int)inc[v].size() % 2) {
            cout << -1 << '\n';
            return 0;
        }
    }
    int startVertex = -1;
    for (int v = 0; v < N; ++v) {
        if (!inc[v].empty()) {
            startVertex = v;
            break;
        }
    }
    vector<char> visV(N, 0);
    if (startVertex != -1) {
        queue<int> q;
        q.push(startVertex);
        visV[startVertex] = 1;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int e : inc[u]) {
                int v = U[e] ^ V[e] ^ u;
                if (!visV[v]) {
                    visV[v] = 1;
                    q.push(v);
                }
            }
        }
        for (int v = 0; v < N; ++v) {
            if (!inc[v].empty() && !visV[v]) {
                cout << -1 << '\n';
                return 0;
            }
        }
    }
    vector<array<int,2>> partner(M, array<int,2>{-1, -1});
    vector<vector<pair<int,int>>> localPairs(N);
    auto side = [&](int e, int v) {
        return U[e] == v ? 0 : 1;
    };
    auto setPair = [&](int v, int a, int b) {
        partner[a][side(a, v)] = b;
        partner[b][side(b, v)] = a;
    };
    for (int v = 0; v < N; ++v) {
        auto &a = inc[v];
        if (a.empty()) continue;
        sort(a.begin(), a.end(), [&](int x, int y) {
            if (C[x] != C[y]) return C[x] < C[y];
            return x < y;
        });
        int d = (int)a.size();
        int half = d / 2;
        int longest = 1;
        for (int l = 0; l < d; ) {
            int r = l + 1;
            while (r < d && C[a[r]] == C[a[l]]) ++r;
            longest = max(longest, r - l);
            l = r;
        }
        if (longest > half) {
            cout << -1 << '\n';
            return 0;
        }
        for (int i = 0; i < half; ++i) {
            int x = a[i];
            int y = a[i + half];
            if (C[x] == C[y]) {
                cout << -1 << '\n';
                return 0;
            }
            setPair(v, x, y);
            localPairs[v].push_back({x, y});
        }
    }
    vector<int> cycle(M, -1);
    int cycles = 0;
    for (int e0 = 0; e0 < M; ++e0) {
        if (cycle[e0] != -1) continue;
        int startV = U[e0];
        int curV = startV;
        int curE = e0;
        while (true) {
            if (cycle[curE] != -1) {
                cout << -1 << '\n';
                return 0;
            }
            cycle[curE] = cycles;
            int nextV = U[curE] ^ V[curE] ^ curV;
            int nextE = partner[curE][side(curE, nextV)];
            curV = nextV;
            curE = nextE;
            if (curV == startV && curE == e0) break;
        }
        ++cycles;
    }
    DSU dsu(cycles);
    for (int v = 0; v < N; ++v) {
        if (localPairs[v].empty()) continue;
        pair<int,int> base = localPairs[v][0];
        for (int i = 1; i < (int)localPairs[v].size(); ++i) {
            auto cur = localPairs[v][i];
            if (dsu.find(cycle[base.first]) ==
                dsu.find(cycle[cur.first])) {
                continue;
            }
            int a = base.first;
            int b = base.second;
            int c = cur.first;
            int d = cur.second;
            if (C[a] != C[c] && C[b] != C[d]) {
                setPair(v, a, c);
                setPair(v, b, d);
                base = {a, c};
            } else if (C[a] != C[d] && C[b] != C[c]) {
                setPair(v, a, d);
                setPair(v, b, c);
                base = {a, d};
            } else {
                cout << -1 << '\n';
                return 0;
            }
            dsu.unite(cycle[a], cycle[c]);
        }
    }
    int rep = dsu.find(cycle[0]);
    for (int e = 1; e < M; ++e) {
        if (dsu.find(cycle[e]) != rep) {
            cout << -1 << '\n';
            return 0;
        }
    }
    int firstEdge = 0;
    int start = U[firstEdge];
    int curV = start;
    int curE = firstEdge;
    vector<int> answer;
    vector<char> used(M, 0);
    for (int step = 0; step < M; ++step) {
        if (used[curE]) {
            cout << -1 << '\n';
            return 0;
        }
        used[curE] = 1;
        answer.push_back(curE);
        int nextV = U[curE] ^ V[curE] ^ curV;
        int nextE = partner[curE][side(curE, nextV)];
        curV = nextV;
        curE = nextE;
    }
    if (curV != start || curE != firstEdge) {
        cout << -1 << '\n';
        return 0;
    }
    cout << start + 1 << '\n';
    for (int i = 0; i < M; ++i) {
        if (i) cout << ' ';
        cout << answer[i] + 1;
    }
    cout << '\n';
}