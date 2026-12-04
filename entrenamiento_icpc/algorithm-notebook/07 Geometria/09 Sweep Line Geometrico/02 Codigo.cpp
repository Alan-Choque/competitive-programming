#include <bits/stdc++.h>
using namespace std;
// Ejemplo simple de sweep:
// longitud total cubierta por union de intervalos [l, r].
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<pair<long long,int>> events;
    events.reserve(2 * n);
    for (int i = 0; i < n; ++i) {
        long long l, r;
        cin >> l >> r;
        events.push_back({l, +1});
        events.push_back({r, -1});
    }
    sort(events.begin(), events.end());
    long long answer = 0;
    long long prev = 0;
    int active = 0;
    for (int i = 0; i < (int)events.size(); ) {
        long long x = events[i].first;
        if (active > 0) {
            answer += x - prev;
        }
        while (i < (int)events.size() &&
               events[i].first == x) {
            active += events[i].second;
            ++i;
        }
        prev = x;
    }
    cout << answer << '\n';
    return 0;
}