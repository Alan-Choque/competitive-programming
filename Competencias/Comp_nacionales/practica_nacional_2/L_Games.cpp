#include <bits/stdc++.h>
using namespace std;
#define ll long long
bool ispowerof2(int x) {
    return (x > 0) && ((x & (x - 1)) == 0);
}

int main() {
    ios::sync_with_stdio(false);cin.tie(0);cout.tie(0);
    int N, Q;
    cin >> N >> Q;
    vector<int> A(N + 1);
    for (int i = 1; i <= N; i++) cin >> A[i];
    vector<ll> pow2(N + 1, 0);
    vector<ll> odd(N + 1, 0);
    vector<int> one(N + 1, 0);

    for (int i = 1; i <= N; i++) {
        pow2[i] = pow2[i - 1];
        odd[i] = odd[i - 1];
        one[i] = one[i - 1];

        if (A[i] == 1) {
            one[i]++;
        } else if (ispowerof2(A[i])) {
            pow2[i] += A[i];
        } else if (A[i] % 2 == 1) {
            odd[i] += A[i];
        }
    }

    while (Q--) {
        int L, R;
        cin >> L >> R;

        ll sum_pow2 = pow2[R] - pow2[L - 1];
        ll sum_odd = odd[R] - odd[L - 1];
        int cnt_ones = one[R] - one[L - 1];

        ll A = sum_pow2 + (cnt_ones + 1) / 2;
        ll B = sum_odd + cnt_ones / 2;
        if (A > B) cout << "A\n";
        else if (B > A) cout << "B\n";
        else cout << "E\n";
    }

    return 0;
}
