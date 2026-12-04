#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    long long N;
    if (!(cin >> N)) return 0;

    // Obtener primos distintos que dividen N
    long long n = N;
    vector<long long> primes;
    for (long long p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            primes.push_back(p);
            while (n % p == 0) n /= p;
        }
    }
    if (n > 1) primes.push_back(n);

    vector<long long> ds;
    if (primes.empty()) {
        ds.push_back(1);
    } else {
        for (long long p : primes) ds.push_back(N / p);
        sort(ds.begin(), ds.end());
        ds.erase(unique(ds.begin(), ds.end()), ds.end());
    }

    cout << ds.size() << "\n";
    for (long long d : ds) {
        cout << 1 << " " << d << "\n";
    }
    return 0;
}
