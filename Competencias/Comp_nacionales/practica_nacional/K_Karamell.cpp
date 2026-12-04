#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    int N;
    cin >> N;
    vector<int> bags(N);
    int total = 0;
    for (int i = 0; i < N; ++i) {
        cin >> bags[i];
        total += bags[i];
    }
    if (total % 2) {
        cout << "-1\n";
        return 0;
    }
    int target = total / 2;
    bitset<10001> dp;
    dp[0] = 1;
    vector<int> parent(target + 1, -1);
    vector<int> prevsum(target + 1, -1); 

    for (int i = 0; i < N; ++i) {
        auto shifted = (dp << bags[i]);
        auto newmask = shifted & ~dp;

        for (int j = bags[i]; j <= target; ++j) {
            if (newmask[j]) {
                parent[j]  = i;
                prevsum[j] = j - bags[i];
            }
        }
        dp |= shifted;
    }
    if (!dp[target]) {
        cout << "-1\n";
        return 0;
    }
    vector<char> used(N, 0); 
    for (int sum = target; sum > 0; sum = prevsum[sum]) {
        int idx = parent[sum];
        used[idx] = 1;
    }
    vector<int> aliceSide, bobSide;
    for (int i = 0; i < N; ++i) {
        if (used[i]) bobSide.push_back(bags[i]);
        else         aliceSide.push_back(bags[i]);
    }
    sort(aliceSide.rbegin(), aliceSide.rend());
    sort(bobSide.rbegin(), bobSide.rend());

    int alice = 0, bob = 0;
    int i = 0, j = 0;
    for (int step = 0; step < N; ++step) {
        if (alice <= bob) {
            cout << aliceSide[i] << " ";
            alice += aliceSide[i];
            i++;
        } else {
            cout << bobSide[j] << " ";
            bob += bobSide[j];
            j++;
        }
    }
    cout << "\n";

    return 0;
}
