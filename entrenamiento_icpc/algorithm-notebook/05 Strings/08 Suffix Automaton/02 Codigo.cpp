#include <bits/stdc++.h>
using namespace std;
struct SuffixAutomaton {
    struct State {
        int len = 0;
        int link = -1;
        array<int, 26> next;
        State() {
            next.fill(-1);
        }
    };
    vector<State> st;
    int last;
    SuffixAutomaton(int maxLen = 0) {
        st.reserve(2 * maxLen + 1);
        st.emplace_back();
        last = 0;
    }
    void extend(char ch) {
        int c = ch - 'a';
        int cur = (int)st.size();
        st.emplace_back();
        st[cur].len = st[last].len + 1;
        int p = last;
        while (p != -1 && st[p].next[c] == -1) {
            st[p].next[c] = cur;
            p = st[p].link;
        }
        if (p == -1) {
            st[cur].link = 0;
        } else {
            int q = st[p].next[c];
            if (st[p].len + 1 == st[q].len) {
                st[cur].link = q;
            } else {
                int clone = (int)st.size();
                st.push_back(st[q]);
                st[clone].len = st[p].len + 1;
                while (p != -1 && st[p].next[c] == q) {
                    st[p].next[c] = clone;
                    p = st[p].link;
                }
                st[q].link = st[cur].link = clone;
            }
        }
        last = cur;
    }
    long long countDistinctSubstrings() const {
        long long ans = 0;
        for (int v = 1; v < (int)st.size(); ++v) {
            ans += st[v].len - st[st[v].link].len;
        }
        return ans;
    }
    bool contains(const string& s) const {
        int u = 0;
        for (char ch : s) {
            int c = ch - 'a';
            if (st[u].next[c] == -1) return false;
            u = st[u].next[c];
        }
        return true;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    SuffixAutomaton sam((int)s.size());
    for (char c : s) sam.extend(c);
    cout << sam.countDistinctSubstrings() << '\n';
    return 0;
}