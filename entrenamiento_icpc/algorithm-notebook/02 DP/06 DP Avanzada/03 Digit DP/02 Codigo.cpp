#include <bits/stdc++.h>
using namespace std;
using ll = long long;
// Ejemplo: contar 0 <= x <= X con suma de digitos exactamente TARGET.
string digits;
ll memo[20][2][172];
bool seen[20][2][172];
int TARGET;
ll solve(int pos, int tight, int sum) {
    if (sum > TARGET) return 0;
    if (pos == (int)digits.size()) {
        return sum == TARGET;
    }
    ll &res = memo[pos][tight][sum];
    if (seen[pos][tight][sum]) return res;
    seen[pos][tight][sum] = true;
    res = 0;
    int limit = tight ? digits[pos] - '0' : 9;
    for (int d = 0; d <= limit; ++d) {
        int ntight = tight && (d == limit);
        res += solve(pos + 1, ntight, sum + d);
    }
    return res;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    unsigned long long X;
    cin >> X >> TARGET;
    digits = to_string(X);
    memset(seen, 0, sizeof(seen));
    cout << solve(0, 1, 0) << '\n';
    return 0;
}