#include <bits/stdc++.h>
using namespace std;
using ll = long long;
ll lcm_safe(ll a, ll b) {
    if (a == 0 || b == 0) return 0;
    return a / std::gcd(a, b) * b;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    ll a, b;
    cin >> a >> b;
    cout << std::gcd(a, b) << '\n';
    cout << lcm_safe(a, b) << '\n';
    return 0;
}