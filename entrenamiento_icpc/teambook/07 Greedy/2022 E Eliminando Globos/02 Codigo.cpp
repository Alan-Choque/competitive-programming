#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    const int MAXH = 1000000;
    vector<int> arrows(MAXH + 1, 0);
    int answer = 0;
    for (int i = 0; i < N; ++i) {
        int h;
        cin >> h;
        if (arrows[h] > 0) {
            --arrows[h];
        } else {
            ++answer;
        }
        ++arrows[h - 1];
    }
    cout << answer << '\n';
}