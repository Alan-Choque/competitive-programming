#include <bits/stdc++.h>
using namespace std;
struct State {
    int link = -1;
    int len = 0;
    array<int, 27> next;
    State() {
        next.fill(-1);
    }
};
struct SuffixAutomaton {
    vector<State> st;
    int last;
    SuffixAutomaton(int reserveStates = 0) {
        st.reserve(reserveStates);
        st.push_back(State());
        last = 0;
    }
    void extend(int c) {
        int cur = (int)st.size();
        st.push_back(State());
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
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M;
    cin >> N >> M;
    string A;
    cin >> A;
    vector<string> dict(M);
    int total = 0;
    for (string& s : dict) {
        cin >> s;
        total += (int)s.size();
    }
    SuffixAutomaton sam(2 * (total + M) + 5);
    for (const string& s : dict) {
        for (char ch : s) {
            sam.extend(ch - 'a');
        }
        // Separator not present in A. It prevents substrings from
        // crossing from one dictionary string to another.
        sam.extend(26);
    }
    string doubled = A;
    if (N > 1) {
        doubled += A.substr(0, N - 1);
    }
    vector<int> longest(doubled.size(), 0);
    int state = 0;
    int matched = 0;
    for (int i = 0; i < (int)doubled.size(); ++i) {
        int c = doubled[i] - 'a';
        while (state != 0 && sam.st[state].next[c] == -1) {
            state = sam.st[state].link;
            matched = sam.st[state].len;
        }
        if (sam.st[state].next[c] != -1) {
            state = sam.st[state].next[c];
            ++matched;
        } else {
            state = 0;
            matched = 0;
        }
        longest[i] = matched;
    }
    vector<int> diff(N + 1, 0);
    auto allRotationsHave = [&](int x) -> bool {
        if (x == 0) return true;
        fill(diff.begin(), diff.end(), 0);
        for (int e = x - 1; e < (int)longest.size(); ++e) {
            if (longest[e] < x) continue;
            int lo = max(0, e - N + 1);
            int hi = min(N - 1, e - x + 1);
            if (lo <= hi) {
                ++diff[lo];
                if (hi + 1 < N) {
                    --diff[hi + 1];
                }
            }
        }
        int active = 0;
        for (int s = 0; s < N; ++s) {
            active += diff[s];
            if (active == 0) {
                return false;
            }
        }
        return true;
    };
    int lo = 0;
    int hi = N;
    while (lo < hi) {
        int mid = (lo + hi + 1) / 2;
        if (allRotationsHave(mid)) {
            lo = mid;
        } else {
            hi = mid - 1;
        }
    }
    cout << lo << '\n';
}