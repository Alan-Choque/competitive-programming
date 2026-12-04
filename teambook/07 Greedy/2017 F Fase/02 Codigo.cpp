#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, K;
    cin >> N >> K;
    vector<int> score(N);
    for (int &x : score) {
        cin >> x;
    }
    sort(
        score.begin(),
        score.end(),
        greater<int>()
    );
    int threshold = score[K - 1];
    int answer = 0;
    for (int x : score) {
        if (x >= threshold) {
            ++answer;
        }
    }
    cout << answer << '\n';
}