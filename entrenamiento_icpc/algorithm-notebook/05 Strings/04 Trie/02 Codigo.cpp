#include <bits/stdc++.h>
using namespace std;
struct Trie {
    struct Node {
        array<int, 26> next;
        int pass = 0;
        int end = 0;
        Node() {
            next.fill(-1);
        }
    };
    vector<Node> t;
    Trie() {
        t.emplace_back();
    }
    void insert(const string& s) {
        int u = 0;
        ++t[u].pass;
        for (char c : s) {
            int x = c - 'a';
            if (t[u].next[x] == -1) {
                t[u].next[x] = (int)t.size();
                t.emplace_back();
            }
            u = t[u].next[x];
            ++t[u].pass;
        }
        ++t[u].end;
    }
    bool contains(const string& s) const {
        int u = 0;
        for (char c : s) {
            int x = c - 'a';
            if (t[u].next[x] == -1) return false;
            u = t[u].next[x];
        }
        return t[u].end > 0;
    }
    int countPrefix(const string& s) const {
        int u = 0;
        for (char c : s) {
            int x = c - 'a';
            if (t[u].next[x] == -1) return 0;
            u = t[u].next[x];
        }
        return t[u].pass;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    Trie trie;
    while (n--) {
        string s;
        cin >> s;
        trie.insert(s);
    }
    while (q--) {
        string p;
        cin >> p;
        cout << trie.countPrefix(p) << '\n';
    }
    return 0;
}