#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;
struct LinearBasis {
    static const int LOG = 64;
    ull basis[LOG]{};
    int rank = 0;
    bool insert(ull x) {
        for (int b = LOG - 1; b >= 0; --b) {
            if (((x >> b) & 1ULL) == 0) continue;
            if (!basis[b]) {
                basis[b] = x;
                ++rank;
                return true;
            }
            x ^= basis[b];
        }
        return false;
    }
    bool canRepresent(ull x) const {
        for (int b = LOG - 1; b >= 0; --b) {
            if (((x >> b) & 1ULL) == 0) continue;
            if (!basis[b]) return false;
            x ^= basis[b];
        }
        return true;
    }
    ull maxXor(ull x = 0) const {
        for (int b = LOG - 1; b >= 0; --b) {
            x = max(x, x ^ basis[b]);
        }
        return x;
    }
};
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    LinearBasis lb;
    while (n--) {
        ull x;
        cin >> x;
        lb.insert(x);
    }
    cout << lb.rank << '\n';
    cout << lb.maxXor() << '\n';
    return 0;
}