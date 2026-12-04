#include <bits/stdc++.h>
using namespace std;
vector<int> lcp_array(
    const string& s,
    const vector<int>& sa
) {
    int n = (int)s.size();
    vector<int> rank(n);
    for (int i = 0; i < n; ++i) {
        rank[sa[i]] = i;
    }
    vector<int> lcp(max(0, n - 1));
    int k = 0;
    for (int i = 0; i < n; ++i) {
        int r = rank[i];
        if (r == n - 1) {
            k = 0;
            continue;
        }
        int j = sa[r + 1];
        while (i + k < n &&
               j + k < n &&
               s[i + k] == s[j + k]) {
            ++k;
        }
        lcp[r] = k;
        if (k > 0) --k;
    }
    return lcp;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    string s;
    cin >> n >> s;
    vector<int> sa(n);
    for (int &x : sa) cin >> x;
    auto lcp = lcp_array(s, sa);
    for (int x : lcp) cout << x << ' ';
    cout << '\n';
    return 0;
}