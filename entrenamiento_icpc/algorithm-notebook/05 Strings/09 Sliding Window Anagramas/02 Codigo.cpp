#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string text, pattern;
    cin >> text >> pattern;
    int n = (int)text.size();
    int m = (int)pattern.size();
    if (m > n) {
        cout << 0 << '\n';
        return 0;
    }
    array<int, 256> need{}, have{};
    for (unsigned char c : pattern) {
        ++need[c];
    }
    for (int i = 0; i < m; ++i) {
        ++have[(unsigned char)text[i]];
    }
    int answer = (have == need);
    for (int r = m; r < n; ++r) {
        --have[(unsigned char)text[r - m]];
        ++have[(unsigned char)text[r]];
        if (have == need) ++answer;
    }
    cout << answer << '\n';
    return 0;
}