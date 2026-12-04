#include <bits/stdc++.h>
using namespace std;
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, A, B;
    cin >> N >> A >> B;
    vector<long double> E(N + 1, 0.0L);
    vector<long double> pref(N + 1, 0.0L);
    for (int r = 1; r <= N; ++r) {
        int lo = max(1, r - B);
        int hi;
        long double sum = 0.0L;
        if (A == 0) {
            hi = r - 1;
            if (lo <= hi) {
                sum = pref[hi] - pref[lo - 1];
            }
            E[r] = ((long double)(B + 1) + sum) / (long double)B;
        } else {
            hi = r - A;
            if (lo <= hi && hi >= 1) {
                hi = min(hi, N);
                sum = pref[hi] - pref[lo - 1];
            }
            int ways = B - A + 1;
            E[r] = 1.0L + sum / (long double)ways;
        }
        pref[r] = pref[r - 1] + E[r];
    }
    cout << fixed << setprecision(10) << (double)E[N] << '\n';
}