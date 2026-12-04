#include <bits/stdc++.h>
using namespace std;
struct AhoCorasick {
    struct Node {
        array<int, 26> next;
        int link = 0;
        vector<int> out;
        Node() {
            next.fill(-1);
        }
    };
    vector<Node> t;
    vector<int> bfsOrder;
    AhoCorasick() {
        t.emplace_back();
    }
    int addString(const string& s, int id) {
        int u = 0;
        for (char c : s) {
            int x = c - 'a';
            if (t[u].next[x] == -1) {
                t[u].next[x] = (int)t.size();
                t.emplace_back();
            }
            u = t[u].next[x];
        }
        t[u].out.push_back(id);
        return u;
    }
    void build() {
        queue<int> q;
        for (int c = 0; c < 26; ++c) {
            int v = t[0].next[c];
            if (v == -1) {
                t[0].next[c] = 0;
            } else {
                t[v].link = 0;
                q.push(v);
            }
        }
        bfsOrder.clear();
        bfsOrder.push_back(0);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            bfsOrder.push_back(u);
            for (int c = 0; c < 26; ++c) {
                int v = t[u].next[c];
                if (v == -1) {
                    t[u].next[c] = t[t[u].link].next[c];
                } else {
                    t[v].link = t[t[u].link].next[c];
                    q.push(v);
                }
            }
        }
    }
    vector<long long> countOccurrences(
        const string& text,
        const vector<int>& terminal,
        int patterns
    ) const {
        vector<long long> cnt(t.size(), 0);
        int u = 0;
        for (char c : text) {
            u = t[u].next[c - 'a'];
            ++cnt[u];
        }
        for (int i = (int)bfsOrder.size() - 1; i > 0; --i) {
            int v = bfsOrder[i];
            cnt[t[v].link] += cnt[v];
        }
        vector<long long> ans(patterns);
        for (int id = 0; id < patterns; ++id) {
            ans[id] = cnt[terminal[id]];
        }
        return ans;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    AhoCorasick aho;
    vector<int> terminal(n);
    for (int i = 0; i < n; ++i) {
        string s;
        cin >> s;
        terminal[i] = aho.addString(s, i);
    }
    aho.build();
    string text;
    cin >> text;
    auto ans = aho.countOccurrences(text, terminal, n);
    for (auto x : ans) cout << x << '\n';
    return 0;
}
