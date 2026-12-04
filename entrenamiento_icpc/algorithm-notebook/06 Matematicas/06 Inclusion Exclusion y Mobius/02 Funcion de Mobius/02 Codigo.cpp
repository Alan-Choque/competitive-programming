#include <bits/stdc++.h>
using namespace std;
vector<int> mobius_sieve(int n) {
    vector<int> mu(n + 1);
    vector<int> primes;
    vector<bool> composite(n + 1, false);
    mu[1] = 1;
    for (int i = 2; i <= n; ++i) {
        if (!composite[i]) {
            primes.push_back(i);
            mu[i] = -1;
        }
        for (int p : primes) {
            if (1LL * i * p > n) break;
            composite[i * p] = true;
            if (i % p == 0) {
                mu[i * p] = 0;
                break;
            }
            mu[i * p] = -mu[i];
        }
    }
    return mu;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    auto mu = mobius_sieve(n);
    for (int i = 1; i <= n; ++i) {
        cout << mu[i] << (i == n ? '\n' : ' ');
    }
    return 0;
}