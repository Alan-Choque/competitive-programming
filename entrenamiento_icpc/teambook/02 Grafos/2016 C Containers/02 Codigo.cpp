#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using State = array<int, 8>;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    State start{}, target{};
    for (int i = 0; i < 8; ++i) cin >> start[i];
    for (int i = 0; i < 8; ++i) cin >> target[i];
    vector<pair<int,int>> edges;
    for (int r = 0; r < 2; ++r)
        for (int c = 0; c + 1 < 4; ++c)
            edges.push_back({r * 4 + c, r * 4 + c + 1});
    for (int c = 0; c < 4; ++c)
        edges.push_back({c, 4 + c});
    map<State, ll> dist;
    priority_queue<pair<ll, State>, vector<pair<ll, State>>, greater<pair<ll, State>>> pq;
    dist[start] = 0;
    pq.push({0, start});
    while (!pq.empty()) {
        auto [d, cur] = pq.top();
        pq.pop();
        auto it = dist.find(cur);
        if (it == dist.end() || it->second != d) continue;
        if (cur == target) {
            cout << d << '\n';
            return 0;
        }
        for (auto [a, b] : edges) {
            ll w = cur[a] + cur[b];
            State nxt = cur;
            swap(nxt[a], nxt[b]);
            ll nd = d + w;
            auto jt = dist.find(nxt);
            if (jt == dist.end() || nd < jt->second) {
                dist[nxt] = nd;
                pq.push({nd, nxt});
            }
        }
    }
}