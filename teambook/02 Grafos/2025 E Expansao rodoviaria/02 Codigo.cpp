#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
struct BFSInfo {
    vector<int> dist;
    vector<unsigned char> ways;
};
static ull key_edge(int a, int b) {
    if (a > b) swap(a, b);
    return (ull)(uint32_t)a << 32 | (uint32_t)b;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    vector<pair<int,int>> edges;
    edges.reserve(m);
    vector<vector<int>> g(n);
    unordered_set<ull> has;
    has.reserve((size_t)m * 2 + 100);
    for (int i = 0; i < m; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        edges.push_back({u, v});
        g[u].push_back(v);
        g[v].push_back(u);
        has.insert(key_edge(u, v));
    }
    auto bfs_info = [&](int s) -> BFSInfo {
        BFSInfo info;
        info.dist.assign(n, -1);
        info.ways.assign(n, 0);
        queue<int> q;
        info.dist[s] = 0;
        info.ways[s] = 1;
        q.push(s);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (int v : g[u]) {
                if (info.dist[v] == -1) {
                    info.dist[v] = info.dist[u] + 1;
                    info.ways[v] = info.ways[u];
                    q.push(v);
                } else if (info.dist[v] == info.dist[u] + 1) {
                    int w = (int)info.ways[v] + (int)info.ways[u];
                    info.ways[v] = (unsigned char)min(2, w);
                }
            }
        }
        return info;
    };
    auto exact_tree_distance = [&](const BFSInfo& info, int v) -> int {
        int d = info.dist[v];
        if (d < 2) return -1;
        return 2 * d - (info.ways[v] >= 2 ? 1 : 0);
    };
    auto verify = [&](const vector<pair<int,int>>& tree) -> bool {
        if ((int)tree.size() != n - 1) return false;
        vector<vector<int>> tg(n);
        for (auto [u, v] : tree) {
            tg[u].push_back(v);
            tg[v].push_back(u);
        }
        vector<char> vis(n, 0);
        queue<int> q;
        vis[0] = 1;
        q.push(0);
        int seen = 0;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            ++seen;
            for (int v : tg[u]) {
                if (!vis[v]) {
                    vis[v] = 1;
                    q.push(v);
                }
            }
        }
        if (seen != n) return false;
        long long count = n - 1;
        for (int u = 0; u < n; ++u) {
            long long d = (long long)tg[u].size();
            count += d * (d - 1) / 2;
            if (count > m) return false;
        }
        if (count != m) return false;
        for (auto [u, v] : tree) {
            if (!has.count(key_edge(u, v))) return false;
        }
        for (int mid = 0; mid < n; ++mid) {
            auto &a = tg[mid];
            for (int i = 0; i < (int)a.size(); ++i) {
                for (int j = i + 1; j < (int)a.size(); ++j) {
                    if (!has.count(key_edge(a[i], a[j]))) {
                        return false;
                    }
                }
            }
        }
        return true;
    };
    auto output_tree = [&](const vector<pair<int,int>>& tree) {
        for (auto [u, v] : tree) {
            cout << u + 1 << ' ' << v + 1 << '\n';
        }
    };
    long long completeEdges = 1LL * n * (n - 1) / 2;
    if (m == completeEdges) {
        vector<pair<int,int>> tree;
        tree.reserve(n - 1);
        for (int v = 1; v < n; ++v) {
            tree.push_back({0, v});
        }
        output_tree(tree);
        return 0;
    }
    int s = -1;
    for (int i = 0; i < n; ++i) {
        if ((int)g[i].size() < n - 1) {
            s = i;
            break;
        }
    }
    if (s == -1) {
        cout << "*\n";
        return 0;
    }
    BFSInfo bs = bfs_info(s);
    int u = -1, best = -1;
    for (int x = 0; x < n; ++x) {
        int d = exact_tree_distance(bs, x);
        if (d > best) {
            best = d;
            u = x;
        }
    }
    if (u == -1) {
        cout << "*\n";
        return 0;
    }
    BFSInfo bu = bfs_info(u);
    int v = -1;
    int diameter = -1;
    for (int x = 0; x < n; ++x) {
        int d = exact_tree_distance(bu, x);
        if (d > diameter) {
            diameter = d;
            v = x;
        }
    }
    if (v == -1 || diameter < 3) {
        cout << "*\n";
        return 0;
    }
    if (diameter == 3) {
        vector<int> universal;
        for (int x = 0; x < n; ++x) {
            if ((int)g[x].size() == n - 1) {
                universal.push_back(x);
            }
        }
        if ((int)universal.size() != 2) {
            cout << "*\n";
            return 0;
        }
        int a = universal[0];
        int b = universal[1];
        vector<int> rest;
        rest.reserve(n - 2);
        for (int x = 0; x < n; ++x) {
            if (x != a && x != b) rest.push_back(x);
        }
        if (rest.size() < 2) {
            cout << "*\n";
            return 0;
        }
        int x0 = rest[0];
        vector<int> sideA, sideB;
        for (int x : rest) {
            if (x == x0 || has.count(key_edge(x0, x))) {
                sideA.push_back(x);
            } else {
                sideB.push_back(x);
            }
        }
        if (sideA.empty() || sideB.empty()) {
            cout << "*\n";
            return 0;
        }
        vector<pair<int,int>> tree;
        tree.reserve(n - 1);
        tree.push_back({a, b});
        for (int x : sideA) tree.push_back({a, x});
        for (int x : sideB) tree.push_back({b, x});
        if (!verify(tree)) {
            tree.clear();
            tree.push_back({a, b});
            for (int x : sideA) tree.push_back({b, x});
            for (int x : sideB) tree.push_back({a, x});
        }
        if (!verify(tree)) {
            cout << "*\n";
            return 0;
        }
        output_tree(tree);
        return 0;
    }
    BFSInfo bv = bfs_info(v);
    int duv = exact_tree_distance(bu, v);
    if (duv != diameter) {
        cout << "*\n";
        return 0;
    }
    vector<int> color(n, -1);
    color[u] = 0;
    color[v] = diameter & 1;
    for (int x = 0; x < n; ++x) {
        if (bu.dist[x] >= 2) {
            int d = exact_tree_distance(bu, x);
            if (d < 0) {
                cout << "*\n";
                return 0;
            }
            color[x] = d & 1;
        } else if (bv.dist[x] >= 2) {
            int d = exact_tree_distance(bv, x);
            if (d < 0) {
                cout << "*\n";
                return 0;
            }
            color[x] = color[v] ^ (d & 1);
        } else {
            if (diameter != 4) {
                cout << "*\n";
                return 0;
            }
            color[x] = 0;
        }
    }
    vector<pair<int,int>> tree;
    tree.reserve(n - 1);
    for (auto [a, b] : edges) {
        if (color[a] != color[b]) {
            tree.push_back({a, b});
            if ((int)tree.size() > n - 1) break;
        }
    }
    if (!verify(tree)) {
        cout << "*\n";
        return 0;
    }
    output_tree(tree);
}