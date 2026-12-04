#include <bits/stdc++.h>
using namespace std;
struct Fenwick {
    int n;
    vector<int> bit;
    Fenwick(int n = 0) : n(n), bit(n + 1, 0) {}
    void add(int idx, int delta) {
        for (++idx; idx <= n; idx += idx & -idx)
            bit[idx] += delta;
    }
    int sumPrefix(int idx) const {
        if (idx < 0) return 0;
        int res = 0;
        for (++idx; idx > 0; idx -= idx & -idx)
            res += bit[idx];
        return res;
    }
    int rangeSum(int l, int r) const {
        if (l > r) return 0;
        return sumPrefix(r) - sumPrefix(l - 1);
    }
};
struct Chunk {
    int l, r;
    bool rev;
};
int N, Q;
string pattern, revPattern, labels;
int M;
vector<vector<int>> tree;
vector<int> parentV, depthV, heavy, subSize;
vector<int> head, pos, vertexAt;
vector<int> chainL, chainR;
vector<char> baseChar;
Fenwick fw, bw;
vector<unsigned char> occF, occB;
vector<int> prefixFunction(const string& p) {
    vector<int> pi(p.size(), 0);
    for (int i = 1; i < (int)p.size(); ++i) {
        int j = pi[i - 1];
        while (j > 0 && p[i] != p[j])
            j = pi[j - 1];
        if (p[i] == p[j]) ++j;
        pi[i] = j;
    }
    return pi;
}
vector<int> piP, piR;
vector<int> kmpStarts(
    int L, int R,
    const string& pat,
    const vector<int>& pi
) {
    vector<int> starts;
    int j = 0;
    for (int i = L; i <= R; ++i) {
        char c = baseChar[i];
        while (j > 0 && c != pat[j])
            j = pi[j - 1];
        if (c == pat[j]) ++j;
        if (j == (int)pat.size()) {
            starts.push_back(i - (int)pat.size() + 1);
            j = pi[j - 1];
        }
    }
    return starts;
}
int countCross(
    const string& left,
    const string& right
) {
    if (M == 1) return 0;
    string s = left + right;
    int split = (int)left.size();
    int j = 0;
    int ans = 0;
    for (int i = 0; i < (int)s.size(); ++i) {
        char c = s[i];
        while (j > 0 && c != pattern[j])
            j = piP[j - 1];
        if (c == pattern[j]) ++j;
        if (j == M) {
            int start = i - M + 1;
            int end = i;
            if (start < split && end >= split)
                ++ans;
            j = piP[j - 1];
        }
    }
    return ans;
}
void buildHLD() {
    parentV.assign(N, -1);
    depthV.assign(N, 0);
    subSize.assign(N, 1);
    heavy.assign(N, -1);
    vector<int> order;
    order.reserve(N);
    parentV[0] = 0;
    order.push_back(0);
    for (int i = 0; i < (int)order.size(); ++i) {
        int u = order[i];
        for (int v : tree[u]) {
            if (v == parentV[u]) continue;
            parentV[v] = u;
            depthV[v] = depthV[u] + 1;
            order.push_back(v);
        }
    }
    for (int oi = N - 1; oi >= 0; --oi) {
        int u = order[oi];
        int best = 0;
        for (int v : tree[u]) {
            if (parentV[v] != u) continue;
            subSize[u] += subSize[v];
            if (subSize[v] > best) {
                best = subSize[v];
                heavy[u] = v;
            }
        }
    }
    head.assign(N, -1);
    pos.assign(N, -1);
    vertexAt.assign(N, -1);
    int timer = 0;
    vector<pair<int,int>> starts;
    starts.push_back({0, 0});
    while (!starts.empty()) {
        auto [u, h] = starts.back();
        starts.pop_back();
        for (int cur = u; cur != -1; cur = heavy[cur]) {
            head[cur] = h;
            pos[cur] = timer;
            vertexAt[timer] = cur;
            ++timer;
            for (int v : tree[cur]) {
                if (parentV[v] == cur && v != heavy[cur]) {
                    starts.push_back({v, v});
                }
            }
        }
    }
    chainL.assign(N, -1);
    chainR.assign(N, -1);
    for (int v = 0; v < N; ++v) {
        if (head[v] == v) {
            chainL[v] = pos[v];
            chainR[v] = pos[v];
        }
    }
    for (int v = 0; v < N; ++v) {
        int h = head[v];
        chainL[h] = min(chainL[h], pos[v]);
        chainR[h] = max(chainR[h], pos[v]);
    }
    baseChar.assign(N, '?');
    for (int v = 0; v < N; ++v)
        baseChar[pos[v]] = labels[v];
}
void setOcc(
    int idx,
    int newF,
    int newB
) {
    if ((int)occF[idx] != newF) {
        fw.add(idx, newF - (int)occF[idx]);
        occF[idx] = newF;
    }
    if ((int)occB[idx] != newB) {
        bw.add(idx, newB - (int)occB[idx]);
        occB[idx] = newB;
    }
}
void recomputeAround(int p) {
    int v = vertexAt[p];
    int h = head[v];
    int Lc = chainL[h];
    int Rc = chainR[h];
    int startL = max(Lc, p - M + 1);
    int startR = min(p, Rc - M + 1);
    if (startL > startR) return;
    int scanL = startL;
    int scanR = min(Rc, startR + M - 1);
    vector<unsigned char> nf(startR - startL + 1, 0);
    vector<unsigned char> nb(startR - startL + 1, 0);
    for (int st : kmpStarts(scanL, scanR, pattern, piP)) {
        if (startL <= st && st <= startR)
            nf[st - startL] = 1;
    }
    for (int st : kmpStarts(scanL, scanR, revPattern, piR)) {
        if (startL <= st && st <= startR)
            nb[st - startL] = 1;
    }
    for (int st = startL; st <= startR; ++st) {
        setOcc(st, nf[st - startL], nb[st - startL]);
    }
}
void initializeOccurrences() {
    fw = Fenwick(N);
    bw = Fenwick(N);
    occF.assign(N, 0);
    occB.assign(N, 0);
    for (int h = 0; h < N; ++h) {
        if (head[h] != h) continue;
        int L = chainL[h];
        int R = chainR[h];
        if (R - L + 1 < M) continue;
        for (int st : kmpStarts(L, R, pattern, piP)) {
            if (st + M - 1 <= R) {
                occF[st] = 1;
                fw.add(st, 1);
            }
        }
        for (int st : kmpStarts(L, R, revPattern, piR)) {
            if (st + M - 1 <= R) {
                occB[st] = 1;
                bw.add(st, 1);
            }
        }
    }
}
vector<Chunk> getPathChunks(int u, int v) {
    vector<Chunk> left, right;
    while (head[u] != head[v]) {
        if (depthV[head[u]] >= depthV[head[v]]) {
            left.push_back({pos[head[u]], pos[u], true});
            u = parentV[head[u]];
        } else {
            right.push_back({pos[head[v]], pos[v], false});
            v = parentV[head[v]];
        }
    }
    if (depthV[u] >= depthV[v]) {
        left.push_back({pos[v], pos[u], true});
    } else {
        right.push_back({pos[u], pos[v], false});
    }
    reverse(right.begin(), right.end());
    left.insert(left.end(), right.begin(), right.end());
    return left;
}
int chunkInternal(const Chunk& c) {
    int len = c.r - c.l + 1;
    if (len < M) return 0;
    int startR = c.r - M + 1;
    if (!c.rev)
        return fw.rangeSum(c.l, startR);
    return bw.rangeSum(c.l, startR);
}
string chunkPrefix(const Chunk& c, int take) {
    int len = c.r - c.l + 1;
    take = min(take, len);
    string s;
    s.reserve(take);
    if (!c.rev) {
        for (int i = 0; i < take; ++i)
            s.push_back(baseChar[c.l + i]);
    } else {
        for (int i = 0; i < take; ++i)
            s.push_back(baseChar[c.r - i]);
    }
    return s;
}
string chunkSuffix(const Chunk& c, int take) {
    int len = c.r - c.l + 1;
    take = min(take, len);
    string s;
    s.reserve(take);
    if (!c.rev) {
        for (int i = take - 1; i >= 0; --i)
            s.push_back(baseChar[c.r - i]);
    } else {
        for (int i = take - 1; i >= 0; --i)
            s.push_back(baseChar[c.l + i]);
    }
    return s;
}
string chunkWhole(const Chunk& c) {
    return chunkPrefix(c, c.r - c.l + 1);
}
int queryPath(int u, int v) {
    auto chunks = getPathChunks(u, v);
    long long ans = 0;
    string tail;
    for (const Chunk& c : chunks) {
        ans += chunkInternal(c);
        if (M > 1) {
            string pref = chunkPrefix(c, M - 1);
            ans += countCross(tail, pref);
            int len = c.r - c.l + 1;
            if (len >= M - 1) {
                tail = chunkSuffix(c, M - 1);
            } else {
                string whole = chunkWhole(c);
                tail += whole;
                if ((int)tail.size() > M - 1) {
                    tail.erase(
                        tail.begin(),
                        tail.end() - (M - 1)
                    );
                }
            }
        }
    }
    return (int)ans;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> N >> Q;
    cin >> pattern;
    cin >> labels;
    M = (int)pattern.size();
    revPattern = pattern;
    reverse(revPattern.begin(), revPattern.end());
    piP = prefixFunction(pattern);
    piR = prefixFunction(revPattern);
    tree.assign(N, {});
    for (int i = 0; i < N - 1; ++i) {
        int u, v;
        cin >> u >> v;
        --u; --v;
        tree[u].push_back(v);
        tree[v].push_back(u);
    }
    buildHLD();
    initializeOccurrences();
    while (Q--) {
        int type;
        cin >> type;
        if (type == 1) {
            int u, v;
            cin >> u >> v;
            --u; --v;
            cout << queryPath(u, v) << '\n';
        } else {
            int u;
            char c;
            cin >> u >> c;
            --u;
            int p = pos[u];
            if (baseChar[p] != c) {
                baseChar[p] = c;
                labels[u] = c;
                recomputeAround(p);
            }
        }
    }
}