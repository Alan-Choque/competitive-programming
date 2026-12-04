#include <bits/stdc++.h>
using namespace std;
bool vowel(char c) {
    return c == 'a' ||
           c == 'e' ||
           c == 'i' ||
           c == 'o' ||
           c == 'u';
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    string v;
    for (char c : s) {
        if (vowel(c)) {
            v.push_back(c);
        }
    }
    int l = 0;
    int r = (int)v.size() - 1;
    while (l < r) {
        if (v[l] != v[r]) {
            cout << "N\n";
            return 0;
        }
        ++l;
        --r;
    }
    cout << "S\n";
}