#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Job {
    ll p, d;
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Job> jobs(n);
    for (auto &j : jobs) {
        cin >> j.p >> j.d;
    }
    sort(jobs.begin(), jobs.end(), [](const Job& a, const Job& b) {
        if (a.d != b.d) return a.d < b.d;
        return a.p < b.p;
    });
    priority_queue<ll> chosen;
    ll totalTime = 0;
    for (auto [p, d] : jobs) {
        chosen.push(p);
        totalTime += p;
        if (totalTime > d) {
            totalTime -= chosen.top();
            chosen.pop();
        }
    }
    cout << chosen.size() << '\n';
    return 0;
}