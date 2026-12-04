#include <bits/stdc++.h>
using namespace std;
vector<int> suffix_array(string s) {
    s.push_back(char(0));
    int n = (int)s.size();
    vector<int> p(n), c(n);
    {
        vector<pair<char,int>> a(n);
        for (int i = 0; i < n; ++i) {
            a[i] = {s[i], i};
        }
        sort(a.begin(), a.end());
        for (int i = 0; i < n; ++i) {
            p[i] = a[i].second;
        }
        c[p[0]] = 0;
        for (int i = 1; i < n; ++i) {
            c[p[i]] = c[p[i - 1]]
                + (a[i].first != a[i - 1].first);
        }
    }
    vector<int> pn(n), cn(n), cnt(n);
    for (int h = 0; (1 << h) < n; ++h) {
        int len = 1 << h;
        for (int i = 0; i < n; ++i) {
            pn[i] = p[i] - len;
            if (pn[i] < 0) pn[i] += n;
        }
        fill(cnt.begin(), cnt.end(), 0);
        for (int x : pn) ++cnt[c[x]];
        for (int i = 1; i < n; ++i) {
            cnt[i] += cnt[i - 1];
        }
        for (int i = n - 1; i >= 0; --i) {
            p[--cnt[c[pn[i]]]] = pn[i];
        }
        cn[p[0]] = 0;
        for (int i = 1; i < n; ++i) {
            pair<int,int> cur = {
                c[p[i]],
                c[(p[i] + len) % n]
            };
            pair<int,int> prev = {
                c[p[i - 1]],
                c[(p[i - 1] + len) % n]
            };
            cn[p[i]] = cn[p[i - 1]] + (cur != prev);
        }
        c.swap(cn);
    }
    p.erase(p.begin());
    return p;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    auto sa = suffix_array(s);
    for (int x : sa) cout << x << ' ';
    cout << '\n';
    return 0;
}