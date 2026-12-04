#include <bits/stdc++.h>
using namespace std;
using ll = long long;
struct Rat {
    // inf = -1 -> -infinity, 0 -> finite, +1 -> +infinity
    int inf = 0;
    ll num = 0;
    ll den = 1; // positive when finite
    static Rat negInf() {
        Rat r;
        r.inf = -1;
        return r;
    }
    static Rat posInf() {
        Rat r;
        r.inf = 1;
        return r;
    }
    static Rat finite(ll n, ll d = 1) {
        Rat r;
        r.inf = 0;
        if (d < 0) {
            n = -n;
            d = -d;
        }
        r.num = n;
        r.den = d;
        return r;
    }
};
int cmpRat(const Rat& a, const Rat& b) {
    if (a.inf != 0 || b.inf != 0) {
        if (a.inf == b.inf) return 0;
        if (a.inf == -1 || b.inf == 1) return -1;
        return 1;
    }
    __int128 L = (__int128)a.num * b.den;
    __int128 R = (__int128)b.num * a.den;
    if (L < R) return -1;
    if (L > R) return 1;
    return 0;
}
Rat maxRat(const Rat& a, const Rat& b) {
    return cmpRat(a, b) >= 0 ? a : b;
}
Rat minRat(const Rat& a, const Rat& b) {
    return cmpRat(a, b) <= 0 ? a : b;
}
struct Interval {
    bool valid = false;
    Rat l, r;
};
struct RawLine {
    ll a, b;
    int id;
};
struct GroupLine {
    ll a, b;
    vector<int> ids;
};
Rat intersectionX(const GroupLine& p, const GroupLine& q) {
    // Slopes are strictly increasing: q.a > p.a.
    // p.a*x+p.b = q.a*x+q.b
    // x = (p.b-q.b)/(q.a-p.a)
    return Rat::finite(p.b - q.b, q.a - p.a);
}
vector<Interval> upperEnvelope(
    vector<RawLine> lines,
    int n
) {
    sort(lines.begin(), lines.end(), [](const RawLine& x, const RawLine& y) {
        if (x.a != y.a) return x.a < y.a;
        if (x.b != y.b) return x.b > y.b;
        return x.id < y.id;
    });
    vector<GroupLine> groups;
    for (int i = 0; i < (int)lines.size(); ) {
        int j = i;
        ll slope = lines[i].a;
        ll bestB = lines[i].b;
        GroupLine g;
        g.a = slope;
        g.b = bestB;
        while (j < (int)lines.size() && lines[j].a == slope) {
            if (lines[j].b == bestB) {
                g.ids.push_back(lines[j].id);
            }
            ++j;
        }
        groups.push_back(move(g));
        i = j;
    }
    vector<int> hull;
    vector<Rat> start;
    for (int idx = 0; idx < (int)groups.size(); ++idx) {
        Rat s;
        while (!hull.empty()) {
            s = intersectionX(groups[hull.back()], groups[idx]);
            // Strict comparison is essential:
            // equality means the previous line is optimal at one point.
            if (cmpRat(s, start.back()) < 0) {
                hull.pop_back();
                start.pop_back();
            } else {
                break;
            }
        }
        if (hull.empty()) {
            s = Rat::negInf();
        }
        hull.push_back(idx);
        start.push_back(s);
    }
    vector<Interval> ans(n);
    Rat zero = Rat::finite(0);
    for (int k = 0; k < (int)hull.size(); ++k) {
        Rat L = start[k];
        Rat R = (
            k + 1 < (int)hull.size()
            ? start[k + 1]
            : Rat::posInf()
        );
        L = maxRat(L, zero);
        if (cmpRat(L, R) > 0) {
            continue;
        }
        for (int id : groups[hull[k]].ids) {
            ans[id] = {true, L, R};
        }
    }
    return ans;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<RawLine> skill;
    vector<RawLine> negFatigue;
    skill.reserve(N);
    negFatigue.reserve(N);
    for (int i = 0; i < N; ++i) {
        ll H, Ht, C, Ct;
        cin >> H >> Ht >> C >> Ct;
        skill.push_back({Ht, H, i});
        negFatigue.push_back({-Ct, -C, i});
    }
    vector<Interval> bestSkill =
        upperEnvelope(skill, N);
    vector<Interval> bestFatigue =
        upperEnvelope(negFatigue, N);
    int answer = 0;
    for (int i = 0; i < N; ++i) {
        if (!bestSkill[i].valid ||
            !bestFatigue[i].valid) {
            continue;
        }
        Rat L = maxRat(
            bestSkill[i].l,
            bestFatigue[i].l
        );
        Rat R = minRat(
            bestSkill[i].r,
            bestFatigue[i].r
        );
        if (cmpRat(L, R) <= 0) {
            ++answer;
        }
    }
    cout << answer << '\n';
}