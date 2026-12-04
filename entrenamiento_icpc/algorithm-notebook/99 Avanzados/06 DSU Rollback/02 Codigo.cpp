#include <bits/stdc++.h>
using namespace std;
struct RollbackDSU {
    struct Change {
        int b;
        int sizeA;
    };
    vector<int> parent, sz;
    vector<Change> history;
    int components;
    RollbackDSU(int n)
        : parent(n), sz(n, 1), components(n) {
        iota(parent.begin(), parent.end(), 0);
    }
    int find(int x) const {
        while (x != parent[x]) {
            x = parent[x];
        }
        return x;
    }
    bool unite(int a, int b) {
        a = find(a);
        b = find(b);
        if (a == b) {
            history.push_back({-1, -1});
            return false;
        }
        if (sz[a] < sz[b]) swap(a, b);
        history.push_back({b, sz[a]});
        parent[b] = a;
        sz[a] += sz[b];
        --components;
        return true;
    }
    int snapshot() const {
        return (int)history.size();
    }
    void rollback(int snap) {
        while ((int)history.size() > snap) {
            Change ch = history.back();
            history.pop_back();
            if (ch.b == -1) continue;
            int b = ch.b;
            int a = parent[b];
            sz[a] = ch.sizeA;
            parent[b] = b;
            ++components;
        }
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    RollbackDSU dsu(n);
    vector<int> snapshots;
    while (q--) {
        string op;
        cin >> op;
        if (op == "union") {
            int a, b;
            cin >> a >> b;
            --a; --b;
            dsu.unite(a, b);
        } else if (op == "snapshot") {
            snapshots.push_back(dsu.snapshot());
            cout << snapshots.back() << '\n';
        } else if (op == "rollback") {
            int snap;
            cin >> snap;
            dsu.rollback(snap);
        } else if (op == "same") {
            int a, b;
            cin >> a >> b;
            --a; --b;
            cout << (dsu.find(a) == dsu.find(b) ? "YES\n" : "NO\n");
        } else if (op == "components") {
            cout << dsu.components << '\n';
        }
    }
    return 0;
}