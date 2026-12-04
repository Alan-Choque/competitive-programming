#include <bits/stdc++.h>
using namespace std;
using ll = long long;
vector<int> buildSuffixArray(vector<int> s) {
    int n = (int)s.size();
    vector<int> vals = s;
    sort(vals.begin(), vals.end());
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    for (int& x : s) {
        x = lower_bound(vals.begin(), vals.end(), x) - vals.begin();
    }
    vector<int> sa(n), rank(n), nrank(n);
    iota(sa.begin(), sa.end(), 0);
    rank = s;
    for (int k = 1; k < n; k <<= 1) {
        sort(sa.begin(), sa.end(), [&](int a, int b) {
            if (rank[a] != rank[b]) {
                return rank[a] < rank[b];
            }
            int ra = (a + k < n ? rank[a + k] : -1);
            int rb = (b + k < n ? rank[b + k] : -1);
            return ra < rb;
        });
        nrank[sa[0]] = 0;
        for (int i = 1; i < n; ++i) {
            int a = sa[i - 1];
            int b = sa[i];
            pair<int,int> pa = {
                rank[a],
                a + k < n ? rank[a + k] : -1
            };
            pair<int,int> pb = {
                rank[b],
                b + k < n ? rank[b + k] : -1
            };
            nrank[b] = nrank[a] + (pa != pb);
        }
        rank.swap(nrank);
        if (rank[sa.back()] == n - 1) break;
    }
    return sa;
}
vector<int> buildLCP(
    const vector<int>& s,
    const vector<int>& sa
) {
    int n = (int)s.size();
    vector<int> rank(n);
    for (int i = 0; i < n; ++i) {
        rank[sa[i]] = i;
    }
    vector<int> lcp(max(0, n - 1), 0);
    int h = 0;
    for (int i = 0; i < n; ++i) {
        int r = rank[i];
        if (r == n - 1) {
            h = 0;
            continue;
        }
        int j = sa[r + 1];
        while (
            i + h < n &&
            j + h < n &&
            s[i + h] == s[j + h]
        ) {
            ++h;
        }
        lcp[r] = h;
        if (h > 0) --h;
    }
    return lcp;
}
ll sumSubarrayMinimums(const vector<int>& a) {
    vector<pair<int,ll>> st;
    ll current = 0;
    ll total = 0;
    for (int x : a) {
        ll count = 1;
        while (!st.empty() && st.back().first >= x) {
            auto [value, cnt] = st.back();
            st.pop_back();
            current -= (ll)value * cnt;
            count += cnt;
        }
        st.push_back({x, count});
        current += (ll)x * count;
        total += current;
    }
    return total;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<int> V(N);
    for (int& x : V) cin >> x;
    vector<int> sa = buildSuffixArray(V);
    vector<int> lcp = buildLCP(V, sa);
    ll pairSum = sumSubarrayMinimums(lcp);
    ll selfSum = 1LL * N * (N + 1) / 2;
    ll numerator =
        selfSum +
        2LL * pairSum;
    ll denominator =
        1LL * N * N;
    ll g = std::gcd(numerator, denominator);
    numerator /= g;
    denominator /= g;
    cout << numerator << '/' << denominator << '\n';
}