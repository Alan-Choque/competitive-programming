#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, C;
    cin >> N >> C;
    vector<ull> pw(C, 1);
    for (int i = C - 2; i >= 0; --i) {
        pw[i] = pw[i + 1] * 26ULL;
    }
    unordered_map<ull, int> freq;
    freq.reserve((size_t)N * 32);
    freq.max_load_factor(0.7);
    for (int i = 0; i < N; ++i) {
        string s;
        cin >> s;
        int star = -1;
        ull base = 0;
        for (int j = 0; j < C; ++j) {
            if (s[j] == '*') {
                star = j;
            } else {
                base += (ull)(s[j] - 'a') * pw[j];
            }
        }
        for (int ch = 0; ch < 26; ++ch) {
            ull key = base + (ull)ch * pw[star];
            ++freq[key];
        }
    }
    int bestCount = -1;
    ull bestKey = 0;
    for (auto [key, count] : freq) {
        if (count > bestCount ||
            (count == bestCount && key < bestKey)) {
            bestCount = count;
            bestKey = key;
        }
    }
    string answer(C, 'a');
    ull x = bestKey;
    for (int i = C - 1; i >= 0; --i) {
        answer[i] = char('a' + (x % 26ULL));
        x /= 26ULL;
    }
    cout << answer << ' ' << bestCount << '\n';
}