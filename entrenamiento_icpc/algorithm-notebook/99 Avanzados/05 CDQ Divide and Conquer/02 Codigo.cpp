#include <bits/stdc++.h>
using namespace std;
struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick(int n) : n(n), bit(n + 1, 0) {}
    void add(int idx, int delta) {
        for (++idx; idx <= n; idx += idx & -idx) {
            bit[idx] += delta;
        }
    }
    int sumPrefix(int idx) const {
        int ans = 0;
        for (++idx; idx > 0; idx -= idx & -idx) {
            ans += bit[idx];
        }
        return ans;
    }
};
struct Node {
    int x, y, z;
    int cnt = 0;
    long long dominatedBefore = 0;
    vector<int> ids;
};
vector<Node> a, tempNodes;
Fenwick* fw = nullptr;
void cdq(int l, int r) {
    if (r - l <= 1) return;
    int m = (l + r) / 2;
    cdq(l, m);
    cdq(m, r);
    int i = l;
    int j = m;
    vector<int> added;
    while (j < r) {
        while (i < m && a[i].y <= a[j].y) {
            fw->add(a[i].z, a[i].cnt);
            added.push_back(i);
            ++i;
        }
        a[j].dominatedBefore += fw->sumPrefix(a[j].z);
        ++j;
    }
    for (int idx : added) {
        fw->add(a[idx].z, -a[idx].cnt);
    }
    int p = l, q = m, k = l;
    while (p < m || q < r) {
        if (q == r ||
            (p < m && make_pair(a[p].y, a[p].z)
                    <= make_pair(a[q].y, a[q].z))) {
            tempNodes[k++] = std::move(a[p++]);
        } else {
            tempNodes[k++] = std::move(a[q++]);
        }
    }
    for (int t = l; t < r; ++t) {
        a[t] = std::move(tempNodes[t]);
    }
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    struct Raw {
        int x, y, z, id;
    };
    vector<Raw> raw(n);
    vector<int> zs;
    for (int i = 0; i < n; ++i) {
        cin >> raw[i].x >> raw[i].y >> raw[i].z;
        raw[i].id = i;
        zs.push_back(raw[i].z);
    }
    sort(zs.begin(), zs.end());
    zs.erase(unique(zs.begin(), zs.end()), zs.end());
    for (auto &p : raw) {
        p.z = lower_bound(zs.begin(), zs.end(), p.z) - zs.begin();
    }
    sort(raw.begin(), raw.end(), [](const Raw& A, const Raw& B) {
        return tie(A.x, A.y, A.z) < tie(B.x, B.y, B.z);
    });
    for (int i = 0; i < n; ) {
        int j = i;
        Node node;
        node.x = raw[i].x;
        node.y = raw[i].y;
        node.z = raw[i].z;
        while (j < n &&
               raw[j].x == raw[i].x &&
               raw[j].y == raw[i].y &&
               raw[j].z == raw[i].z) {
            node.ids.push_back(raw[j].id);
            ++node.cnt;
            ++j;
        }
        a.push_back(std::move(node));
        i = j;
    }
    tempNodes.resize(a.size());
    Fenwick fenwick((int)zs.size());
    fw = &fenwick;
    cdq(0, (int)a.size());
    vector<long long> answer(n);
    for (auto &node : a) {
        long long total =
            node.dominatedBefore + node.cnt;
        for (int id : node.ids) {
            answer[id] = total;
        }
    }
    for (long long x : answer) {
        cout << x << '\n';
    }
    return 0;
}