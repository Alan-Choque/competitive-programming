#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string message, crib;
    cin >> message >> crib;
    int n = (int)message.size();
    int m = (int)crib.size();
    int answer = 0;
    for (int start = 0; start + m <= n; ++start) {
        bool possible = true;
        for (int j = 0; j < m; ++j) {
            if (message[start + j] == crib[j]) {
                possible = false;
                break;
            }
        }
        answer += possible;
    }
    cout << answer << '\n';
}