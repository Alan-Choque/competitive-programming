#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct River {
    ll x1, y1, x2, y2;
};
struct Event {
    ll x;
    ll y1, y2;
    int delta;
    bool operator<(const Event& other) const {
        return x < other.x;
    }
};
struct SegTree {
    int n;
    const vector<ll>* ys;
    vector<int> cover;
    vector<ll> len;
    SegTree(const vector<ll>& coords)
        : n(max(0, (int)coords.size() - 1)),
          ys(&coords),
          cover(4 * max(1, n), 0),
          len(4 * max(1, n), 0) {}
    void pull(int p, int l, int r) {
        if (cover[p] > 0) {
            len[p] = (*ys)[r + 1] - (*ys)[l];
        } else if (l == r) {
            len[p] = 0;
        } else {
            len[p] = len[p * 2] + len[p * 2 + 1];
        }
    }
    void update(int ql, int qr, int delta) {
        if (ql > qr || n == 0) return;
        update(1, 0, n - 1, ql, qr, delta);
    }
    void update(
        int p, int l, int r,
        int ql, int qr, int delta
    ) {
        if (qr < l || r < ql) return;
        if (ql <= l && r <= qr) {
            cover[p] += delta;
            pull(p, l, r);
            return;
        }
        int m = (l + r) / 2;
        update(p * 2, l, m, ql, qr, delta);
        update(p * 2 + 1, m + 1, r, ql, qr, delta);
        pull(p, l, r);
    }
    ll coveredLength() const {
        return n == 0 ? 0 : len[1];
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<River> rivers(N);
    for (auto& s : rivers) {
        cin >> s.x1 >> s.y1 >> s.x2 >> s.y2;
    }
    int P;
    cin >> P;
    ll TX1, TY1, TX2, TY2;
    cin >> TX1 >> TY1 >> TX2 >> TY2;
    ll territoryArea =
        (TX2 - TX1) *
        (TY2 - TY1);
    auto enough = [&](ll r) -> bool {
        vector<Event> events;
        vector<ll> ys;
        events.reserve(2 * N);
        ys.reserve(2 * N);
        for (const auto& s : rivers) {
            ll x1 = max(
                TX1,
                min(s.x1, s.x2) - r
            );
            ll x2 = min(
                TX2,
                max(s.x1, s.x2) + r
            );
            ll y1 = max(
                TY1,
                min(s.y1, s.y2) - r
            );
            ll y2 = min(
                TY2,
                max(s.y1, s.y2) + r
            );
            if (x1 >= x2 || y1 >= y2) {
                continue;
            }
            events.push_back({x1, y1, y2, +1});
            events.push_back({x2, y1, y2, -1});
            ys.push_back(y1);
            ys.push_back(y2);
        }
        if (events.empty()) {
            return false;
        }
        sort(events.begin(), events.end());
        sort(ys.begin(), ys.end());
        ys.erase(unique(ys.begin(), ys.end()), ys.end());
        SegTree seg(ys);
        ll area = 0;
        ll prevX = events[0].x;
        int i = 0;
        while (i < (int)events.size()) {
            ll x = events[i].x;
            area +=
                (x - prevX) *
                seg.coveredLength();
            int j = i;
            while (
                j < (int)events.size() &&
                events[j].x == x
            ) {
                int l =
                    lower_bound(
                        ys.begin(),
                        ys.end(),
                        events[j].y1
                    ) - ys.begin();
                int rr =
                    lower_bound(
                        ys.begin(),
                        ys.end(),
                        events[j].y2
                    ) - ys.begin();
                seg.update(
                    l,
                    rr - 1,
                    events[j].delta
                );
                ++j;
            }
            // Early exit: the swept area is already enough.
            if (100LL * area >= 1LL * P * territoryArea) {
                return true;
            }
            prevX = x;
            i = j;
        }
        return
            100LL * area >=
            1LL * P * territoryArea;
    };
    ll lo = 0;
    ll hi = max(
        TX2 - TX1,
        TY2 - TY1
    );
    while (lo < hi) {
        ll mid = (lo + hi) / 2;
        if (enough(mid)) {
            hi = mid;
        } else {
            lo = mid + 1;
        }
    }
    cout << lo << '\n';
}