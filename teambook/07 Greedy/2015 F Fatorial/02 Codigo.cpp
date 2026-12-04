#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<int> fact = {1};
    for (int k = 2; ; ++k) {
        long long nxt = 1LL * fact.back() * k;
        if (nxt > N)
            break;
        fact.push_back((int)nxt);
    }
    int answer = 0;
    for (int i = (int)fact.size() - 1; i >= 0; --i) {
        answer += N / fact[i];
        N %= fact[i];
    }
    cout << answer << '\n';
}