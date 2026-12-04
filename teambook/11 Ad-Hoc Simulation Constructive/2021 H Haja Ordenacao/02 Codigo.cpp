#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    cin >> n >> k;
    vector<int> colorPos(n + 1);
    vector<int> colorValue(n + 1);
    for (int pos = 1; pos <= n; ++pos) {
        int value, color;
        cin >> value >> color;
        colorPos[pos] = color;
        colorValue[value] = color;
    }
    for (int x = 1; x <= n; ++x) {
        if (colorPos[x] != colorValue[x]) {
            cout << "N\n";
            return 0;
        }
    }
    cout << "Y\n";
    return 0;
}