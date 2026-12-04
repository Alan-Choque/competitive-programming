#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    string s;
    cin >> N >> s;
    long long answer = 0;
    for (int i = 0; i < N; ) {
        int j = i + 1;
        while (j < N && s[j] == s[i]) {
            ++j;
        }
        int len = j - i;
        if (s[i] == 'a' && len >= 2) {
            answer += len;
        }
        i = j;
    }
    cout << answer << '\n';
}