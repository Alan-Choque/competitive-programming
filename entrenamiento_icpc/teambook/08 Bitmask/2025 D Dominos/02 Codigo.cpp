#include <bits/stdc++.h>
using namespace std;
static const int E = 21;
static const int SZ = 1 << E;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int edgeId[7][7];
    memset(edgeId, -1, sizeof(edgeId));
    int U[E], V[E];
    unsigned char usedEdge[E], parityToggle[E];
    int eid = 0;
    for (int a = 1; a <= 6; ++a) {
        for (int b = a; b <= 6; ++b) {
            edgeId[a][b] = edgeId[b][a] = eid;
            U[eid] = a - 1;
            V[eid] = b - 1;
            usedEdge[eid] = (1u << U[eid]) | (1u << V[eid]);
            parityToggle[eid] = (U[eid] == V[eid]) ? 0 : usedEdge[eid];
            ++eid;
        }
    }
    vector<unsigned long long> component(SZ);
    vector<unsigned char> used(SZ, 0), parity(SZ, 0);
    vector<int> dp(SZ, 0);
    unsigned long long initial = 0;
    for (int v = 0; v < 6; ++v)
        initial |= (unsigned long long)(1u << v) << (6 * v);
    component[0] = initial;
    for (int mask = 1; mask < SZ; ++mask) {
        int e = __builtin_ctz(mask);
        int prev = mask & (mask - 1);
        used[mask] = used[prev] | usedEdge[e];
        parity[mask] = parity[prev] ^ parityToggle[e];
        unsigned long long state = component[prev];
        int u = U[e], v = V[e];
        if (u != v) {
            unsigned int cu = (state >> (6 * u)) & 63ULL;
            unsigned int cv = (state >> (6 * v)) & 63ULL;
            if (cu != cv) {
                unsigned int merged = cu | cv;
                for (int x = 0; x < 6; ++x) {
                    unsigned int cx = (state >> (6 * x)) & 63ULL;
                    if (cx == cu || cx == cv) {
                        state &= ~(63ULL << (6 * x));
                        state |= (unsigned long long)merged << (6 * x);
                    }
                }
            }
        }
        component[mask] = state;
        if (__builtin_popcount((int)parity[mask]) > 2) continue;
        unsigned int vertices = used[mask];
        int first = __builtin_ctz(vertices);
        unsigned int comp = (state >> (6 * first)) & 63ULL;
        if ((comp & vertices) == vertices)
            dp[mask] = 1;
    }
    for (int b = 0; b < E; ++b) {
        int bit = 1 << b;
        for (int mask = 0; mask < SZ; ++mask)
            if (mask & bit)
                dp[mask] += dp[mask ^ bit];
    }
    int T;
    cin >> T;
    while (T--) {
        int N;
        cin >> N;
        int mask = 0;
        for (int i = 0; i < N; ++i) {
            int a, b;
            cin >> a >> b;
            mask |= 1 << edgeId[a][b];
        }
        cout << dp[mask] << '\n';
    }
}