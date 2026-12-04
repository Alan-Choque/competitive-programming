#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Job {
    ll l, r, c;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    ll S;
    cin >> N >> S;
    vector<Job> jobs(N);
    for (auto &j : jobs) {
        cin >> j.l >> j.r >> j.c;
    }
    sort(jobs.begin(), jobs.end(), [](const Job& a, const Job& b) {
        if (a.l != b.l) return a.l < b.l;
        return a.r < b.r;
    });
    vector<int> byR(N);
    iota(byR.begin(), byR.end(), 0);
    sort(byR.begin(), byR.end(), [&](int a, int b) {
        if (jobs[a].r != jobs[b].r) return jobs[a].r < jobs[b].r;
        return jobs[a].l < jobs[b].l;
    });
    vector<ll> base(N, 0);
    priority_queue<pair<ll,int>> active;
    ll finishedBest = 0;
    int ptrR = 0;
    for (int i = 0; i < N; ) {
        int j = i;
        ll start = jobs[i].l;
        ll dayBefore = start - 1;
        while (ptrR < N && jobs[byR[ptrR]].r < dayBefore) {
            int id = byR[ptrR++];
            finishedBest = max(
                finishedBest,
                base[id] + S * jobs[id].r
            );
        }
        while (!active.empty() &&
               jobs[active.top().second].r < dayBefore) {
            active.pop();
        }
        ll bestBefore = finishedBest;
        if (!active.empty()) {
            bestBefore = max(
                bestBefore,
                active.top().first + S * dayBefore
            );
        }
        bestBefore = max(bestBefore, 0LL);
        while (j < N && jobs[j].l == start) {
            base[j] =
                bestBefore -
                jobs[j].c -
                S * dayBefore;
            ++j;
        }
        for (int k = i; k < j; ++k) {
            active.push({base[k], k});
        }
        i = j;
    }
    ll answer = 0;
    for (int i = 0; i < N; ++i) {
        answer = max(
            answer,
            base[i] + S * jobs[i].r
        );
    }
    cout << max(0LL, answer) << '\n';
}