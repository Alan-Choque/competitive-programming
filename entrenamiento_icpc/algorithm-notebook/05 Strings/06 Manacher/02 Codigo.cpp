#include <bits/stdc++.h>
using namespace std;
vector<int> manacherOdd(const string& s) {
    int n = (int)s.size();
    vector<int> d1(n);
    int l = 0, r = -1;
    for (int i = 0; i < n; ++i) {
        int k = (i > r)
            ? 1
            : min(d1[l + r - i], r - i + 1);
        while (i - k >= 0 &&
               i + k < n &&
               s[i - k] == s[i + k]) {
            ++k;
        }
        d1[i] = k;
        if (i + k - 1 > r) {
            l = i - k + 1;
            r = i + k - 1;
        }
    }
    return d1;
}
vector<int> manacherEven(const string& s) {
    int n = (int)s.size();
    vector<int> d2(n);
    int l = 0, r = -1;
    for (int i = 0; i < n; ++i) {
        int k = (i > r)
            ? 0
            : min(d2[l + r - i + 1], r - i + 1);
        while (i - k - 1 >= 0 &&
               i + k < n &&
               s[i - k - 1] == s[i + k]) {
            ++k;
        }
        d2[i] = k;
        if (i + k - 1 > r) {
            l = i - k;
            r = i + k - 1;
        }
    }
    return d2;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    auto d1 = manacherOdd(s);
    auto d2 = manacherEven(s);
    int best = 0;
    for (int x : d1) best = max(best, 2 * x - 1);
    for (int x : d2) best = max(best, 2 * x);
    cout << best << '\n';
    return 0;
}