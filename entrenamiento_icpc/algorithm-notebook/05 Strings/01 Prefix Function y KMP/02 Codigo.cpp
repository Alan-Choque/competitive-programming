#include <bits/stdc++.h>
using namespace std;
vector<int> prefix_function(const string& s) {
    int n = (int)s.size();
    vector<int> pi(n);
    for (int i = 1; i < n; ++i) {
        int j = pi[i - 1];
        while (j > 0 && s[i] != s[j]) {
            j = pi[j - 1];
        }
        if (s[i] == s[j]) ++j;
        pi[i] = j;
    }
    return pi;
}
vector<int> kmp_occurrences(const string& text, const string& pattern) {
    string s = pattern + "#" + text;
    vector<int> pi = prefix_function(s);
    vector<int> occ;
    int m = (int)pattern.size();
    for (int i = m + 1; i < (int)s.size(); ++i) {
        if (pi[i] == m) {
            int endInText = i - (m + 1);
            int start = endInText - m + 1;
            occ.push_back(start);
        }
    }
    return occ;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string text, pattern;
    cin >> text >> pattern;
    auto occ = kmp_occurrences(text, pattern);
    for (int pos : occ) cout << pos << ' ';
    cout << '\n';
    return 0;
}