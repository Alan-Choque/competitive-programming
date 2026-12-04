#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string M, N;
    cin >> M >> N;
    vector<int> idM(M.size(), -1);
    vector<int> idN(N.size(), -1);
    int stars = 0;
    for (int i = 0; i < (int)M.size(); ++i) {
        if (M[i] == '*') {
            idM[i] = stars++;
        }
    }
    for (int i = 0; i < (int)N.size(); ++i) {
        if (N[i] == '*') {
            idN[i] = stars++;
        }
    }
    int totalMasks = 1 << stars;
    for (int mask = 0; mask < totalMasks; ++mask) {
        int divisor = 0;
        for (int i = 0; i < (int)N.size(); ++i) {
            int bit;
            if (N[i] == '*') {
                bit = (mask >> idN[i]) & 1;
            } else {
                bit = N[i] - '0';
            }
            divisor = (divisor << 1) | bit;
        }
        // N' siempre contiene al menos un 1 conocido, por lo tanto divisor > 0.
        int rem = 0;
        for (int i = 0; i < (int)M.size(); ++i) {
            int bit;
            if (M[i] == '*') {
                bit = (mask >> idM[i]) & 1;
            } else {
                bit = M[i] - '0';
            }
            rem = (2 * rem + bit) % divisor;
        }
        if (rem != 0) {
            continue;
        }
        string answer = M;
        for (int i = 0; i < (int)answer.size(); ++i) {
            if (answer[i] == '*') {
                answer[i] =
                    char('0' + ((mask >> idM[i]) & 1));
            }
        }
        cout << answer << '\n';
        return 0;
    }
    return 0;
}