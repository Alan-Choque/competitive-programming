#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    int K;
    cin >> s >> K;
    int n = (int)s.size();
    for (int r = 0; r < K; ++r) {
        vector<char> chars;
        for (int i = r; i < n; i += K) {
            chars.push_back(s[i]);
        }
        sort(chars.begin(), chars.end());
        int p = 0;
        for (int i = r; i < n; i += K) {
            s[i] = chars[p++];
        }
    }
    cout << s << '\n';
}