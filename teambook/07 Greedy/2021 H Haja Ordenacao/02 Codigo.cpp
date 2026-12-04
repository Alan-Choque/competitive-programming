#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    cin >> N >> K;
    vector<int> posColor(N + 1);
    vector<int> valueColor(N + 1);
    for (int pos = 1; pos <= N; ++pos) {
        int value, color;
        cin >> value >> color;
        posColor[pos] = color;
        valueColor[value] = color;
    }
    for (int i = 1; i <= N; ++i) {
        if (posColor[i] != valueColor[i]) {
            cout << "N\n";
            return 0;
        }
    }
    cout << "Y\n";
}