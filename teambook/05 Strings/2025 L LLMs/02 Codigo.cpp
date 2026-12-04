#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<string> word(N);
    vector<ll> X(N), Y(N);
    unordered_map<string, int> id;
    id.reserve(N * 2);
    id.max_load_factor(0.7);
    for (int i = 0; i < N; ++i) {
        cin >> word[i] >> X[i] >> Y[i];
        id[word[i]] = i;
    }
    int M;
    cin >> M;
    vector<string> text(M);
    for (string& s : text) {
        cin >> s;
    }
    int Q, K;
    cin >> Q >> K;
    while (Q--) {
        int F;
        cin >> F;
        vector<string> query(F);
        for (string& s : query) {
            cin >> s;
        }
        string predicted = "*";
        for (int k = K; k >= 1; --k) {
            int qStart = F - k;
            bool hasCandidate = false;
            ll sumX = 0;
            ll sumY = 0;
            for (int start = 0; start + k < M; ++start) {
                bool match = true;
                for (int j = 0; j < k; ++j) {
                    if (text[start + j] != query[qStart + j]) {
                        match = false;
                        break;
                    }
                }
                if (!match) continue;
                hasCandidate = true;
                const string& candidate = text[start + k];
                auto it = id.find(candidate);
                if (it != id.end()) {
                    int idx = it->second;
                    sumX += X[idx];
                    sumY += Y[idx];
                }
                // If the candidate is outside the dictionary,
                // its vector is (0,0), so it adds nothing.
            }
            if (!hasCandidate) {
                continue;
            }
            ll bestScore = LLONG_MIN;
            int best = 0;
            for (int i = 0; i < N; ++i) {
                ll score = X[i] * sumX + Y[i] * sumY;
                if (score > bestScore) {
                    bestScore = score;
                    best = i;
                }
            }
            predicted = word[best];
            break;
        }
        for (int i = 0; i < F; ++i) {
            if (i) cout << ' ';
            cout << query[i];
        }
        cout << ' ' << predicted << '\n';
    }
}